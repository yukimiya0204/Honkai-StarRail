const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");
const { test } = require("node:test");

class Element {
    constructor(tagName = "div") {
        this.tagName = tagName;
        this.children = [];
        this.classList = { add() {}, remove() {} };
        this.style = { setProperty() {} };
    }
    set innerHTML(value) {
        this.children = [];
    }
    appendChild(child) {
        this.children.push(child);
    }
    append(...children) {
        this.children.push(...children);
    }
}

function loadUI() {
    const html = fs.readFileSync(path.join(__dirname, "index.html"), "utf8");
    const script = html.match(/<script>([\s\S]*?)<\/script>/)[1];
    const elements = new Map();
    const module = {};
    const alerts = [];
    const context = vm.createContext({
        window: { Module: module },
        Module: module,
        console: { log() {}, error() {} },
        document: {
            createElement: tag => new Element(tag),
            getElementById(id) {
                if (!elements.has(id)) elements.set(id, new Element());
                return elements.get(id);
            }
        },
        fetch: async () => ({ ok: true, json: async () => ({ lightcones: [] }) }),
        alert: message => alerts.push(message)
    });
    vm.runInContext(script, context);
    return {
        run: code => vm.runInContext(code, context),
        context, elements, module, alerts
    };
}

test("each character config uses valid fields and the required level ranges", () => {
    const ui = loadUI();
    const configs = ui.run("CHARACTER_TRAJECTORY_OPTIONS");
    const fields = ui.run("TRAJECTORY_FIELD_INDEX");
    for (const options of Object.values(configs)) {
        assert.equal(options.length, 4);
        assert.deepEqual(Array.from(options, option => option.field),
            ["BasicTrajectory", "SkillTrajectory", "UltTrajectory", "GiftTrajectory"]);
        assert.deepEqual(Array.from(options, option => option.label),
            ["通常攻撃", "戦闘スキル", "必殺技", "天賦"]);
        assert.equal(new Set(options.map(option => option.field)).size, options.length);
        for (const option of options) {
            assert.ok(Object.hasOwn(fields, option.field));
            assert.equal(option.max, option.field === "BasicTrajectory" ? 7 : 12);
        }
    }
    assert.equal(configs.Blade.length, 4);
    assert.equal(configs.Himeko.length, 4);
    assert.equal(configs.Clara.length, 4);
});

test("each trajectory is one row with every level available", () => {
    const ui = loadUI();
    ui.run("partySlots = ['Himeko', 'Clara', 'Blade', null]; renderTrajectorySlots();");
    const columns = ui.elements.get("trajectory-slots").children;
    assert.equal(columns.length, 4);
    for (const [index, count] of [[0, 4], [1, 4], [2, 4]]) {
        const rows = columns[index].children.slice(1);
        assert.equal(rows.length, count);
        for (const row of rows) {
            const [label, select] = row.children;
            assert.equal(row.className, "trajectory-level-row");
            assert.equal(label.htmlFor, select.id);
            const max = select.id.endsWith("-BasicTrajectory") ? 7 : 12;
            assert.deepEqual(select.children.map(option => option.value),
                Array.from({ length: max }, (_, i) => String(i + 1)));
        }
    }
    assert.equal(columns[3].children[0].textContent, "未選択");
});

test("values survive rendering and character switching without sharing slots", () => {
    const ui = loadUI();
    ui.run("partySlots = ['Himeko', 'Himeko', null, null]; renderTrajectorySlots();");
    const select = ui.elements.get("trajectory-slots").children[0].children[2].children[1];
    select.value = "12";
    select.onchange();
    ui.run("partySlots[0] = 'Clara'; renderTrajectorySlots();");
    ui.run("partySlots[0] = 'Himeko'; renderTrajectorySlots();");
    assert.equal(ui.run("getTrajectoryValues(0, 'Himeko')[1]"), 12);
    assert.equal(ui.run("getTrajectoryValues(1, 'Himeko')[1]"), 1);
    assert.equal(ui.elements.get("trajectory-slots").children[0].children[2].children[1].value, "12");
});

function prepareBattle(ui, fail = false) {
    const memory = new Map();
    const freed = [];
    let nextPointer = 100;
    let captured;
    Object.assign(ui.module, {
        _malloc(size) {
            const ptr = nextPointer;
            nextPointer += size + 4;
            return ptr;
        },
        _free: ptr => freed.push(ptr),
        setValue: (ptr, value) => memory.set(ptr, value),
        _initBattle(...args) {
            captured = {
                count: args[1],
                levels: Array.from({ length: args[1] * 4 }, (_, i) => memory.get(args[6] + i * 4))
            };
            if (fail) throw new Error("test initialization failure");
        },
        _status_CalcAgain() {},
        _getBattleState: () => 1,
        UTF8ToString: () => '{"party":[],"enemies":[]}'
    });
    ui.context.lengthBytesUTF8 = str => Buffer.byteLength(str);
    ui.context.stringToUTF8 = () => {};
    ui.run(`
        renderStatusPreview = () => {};
        showScreen = () => {};
        partySlots = [null, 'Himeko', null, 'Clara'];
        enemySlots = ['Test', null, null, null, null];
        getTrajectoryValues(1, 'Himeko').splice(0, 4, 7, 2, 12, 11);
        getTrajectoryValues(3, 'Clara').splice(0, 4, 6, 8, 1, 7);
    `);
    return { captured: () => captured, freed };
}

test("sparse party slots send only four fields in character order and release memory", () => {
    const ui = loadUI();
    const battle = prepareBattle(ui);
    ui.run("goToStatusConfirm();");
    assert.equal(battle.captured().count, 2);
    assert.deepEqual(battle.captured().levels,
        [7, 2, 12, 11, 6, 8, 1, 7]);
    assert.equal(battle.freed.length, 9);
    assert.equal(ui.alerts.length, 0);
});

test("failed initialization releases memory, reports an error and does not show success", () => {
    const ui = loadUI();
    const battle = prepareBattle(ui, true);
    ui.run("showScreen = () => { throw new Error('must not show success'); };");
    ui.run("goToStatusConfirm();");
    assert.equal(battle.freed.length, 9);
    assert.equal(ui.alerts.length, 1);
});
