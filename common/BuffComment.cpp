#include <sstream>

#include "BuffComment.h"
#include "BuffId.h"


std::string commentedBuff(BuffEntry& buff, BattleContext& ctx){
    std::ostringstream oss;
    switch (buff.buffId)
    {//キャラクターのバフ・デバフ
        //クラーラ
    case BUFFID_CLARA_DMG_MIGRATION_ULT:
        oss << "命令じゃなくて約束: 受けるダメージが" << buff.value * 100 << "%ダウン。残り" << buff.duration << "ターン";
        break;
    case BUFFID_CLARA_AGGRO_UP_ULT:
        oss << "命令じゃなくて約束: アグロ +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_CLARA_DMG_MIGRATION_TALENT:
        oss << "庇護: 受けるダメージ-" << buff.value * 100 << "%。";
        break;
    case BUFFID_CLARA_COUNTER_STACK:
        oss << "強化反撃: 自身以外の味方が攻撃を受けてもカウンターを行い、カウンターのダメージ倍率がアップする。残り" << buff.stack << "回。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_CLARA_ADDITIONAL3:
        oss << "追加能力3: 反撃のダメージ倍率 +" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_CLARA_COUNTER_MARK:
        oss << "クラーラのカウンターマーク" ;
        break;
        //姫子
    case DEBUFFID_HIMEKO_ADDITIONAL1:
        oss << "燃焼 (姫子の攻撃力%)" << buff.value * 100 << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_HIMEKO_ADDITIONAL3:
        oss << "道標: 会心率 + " << buff.value * 100 << "%。";
        break;
    case BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP:
        oss << "BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP  value: " << buff.value * 100 << "duration" << buff.duration;
        break;
        //ゼーレ
    case BUFFID_SEELE_ADDITIONAL1:
        oss << "夜行: 与ダメージ + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_SEELE_ADDITIONAL2:
        oss << "増幅(追加能力2): 量子属性耐性貫通 + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_SEELE_SKILL_SPD_BOOST:
        oss << "加速: 速度 + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_SEELE_GIFT_DMG_ALL_UP:
        oss << "増幅(天賦): 与ダメージ + " << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    //ブローニャ
    case BUFFID_BRONYA_ADDITIONAL1:
        oss << "追加能力1: 与ダメージup +" << buff.value * 100 << "%。";
        break;
    case BUFFID_BRONYA_ADDITIONAL3:
        oss << "陣地(追加能力3): 防御力" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BRONYA_SKILL_DMG_ALL_UP:
        oss << "ダメージアップ: 与ダメージ +" << buff.value * 100 << "%。"<<"残り" << buff.duration << "ターン";
        break;
    case BUFFID_BRONYA_ULT_ATTACK_UP:
        oss << "ベロブルグ行進曲: 攻撃力 +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BRONYA_ULT_CRIT_DMG_UP:
        oss << "ベロブルグ行進曲: 会心ダメージ +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    //ヴェルト
    case BUFFID_WELT_ADDITIONAL1:
        oss << "追加能力1: 与ダメージup +" << buff.value * 100 << "%。";
        break;
    case BUFFID_WELT_ADDITIONAL3:
        oss << "追加能力3: " << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_SKILL_SPD_DOWN:
        oss << "スキル速度低下: 速度 -" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_ULT_SPD_DOWN:
        oss << "必殺技速度低下: 速度 -" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_IMPRISONED:
        oss << "幽閉: 行動不能";
        break;
    case DEBUFFID_WELT_ULT_WEIGHTLESS:
        oss << "必殺技無重力: 行動不能";
        break;
    case DEBUFFID_WELT_GIFT_WEIGHTLESS_SPD_DOWN:
        oss << "天賦無重力: 速度 -" << buff.value * 100 << "%。";
        break;
    case DEBUFFID_WELT_GIFT_WEIGHTLESS_DEF_DOWN:
        oss << "天賦無重力: 防御力 -" << buff.value * 100 << "%。";
        break;
    //白露
    case BUFFID_BAILU_ULT_BUFF:
        oss << "生生: 攻撃を受けるとHPが回復する。(回復量" << buff.value  << ")。(残り回数" << buff.ableCount << ")。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BAILU_GIFT_HP_UP:
        oss << "岐黄精義: 最大HP +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_BAILU_MIGRATION_UP:
        oss << "鱗淵の恩沢: 受けるダメージ -" << buff.value * 100 << "%。" ;
        break;
    //停雲
    case BUFFID_TINGYUN_ADDITIONAL1:
        oss << "留晴(追加能力1): 速度 +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    case BUFFID_TINGYUN_ADDITIONAL2:
        oss << "除災(追加能力2): 通常攻撃与ダメージ +" << buff.value * 100 << "%。" ;
        break;
    case BUFFID_TINGYUN_SKILL:
    {
        Status* s = ctx.getCharStatusById(buff.sourceId);
        int atkValue = s->Atk * buff.value;
        oss << "賜福: 攻撃力 +" << atkValue << "。(攻撃％)" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    }    
    case BUFFID_TINGYUN_ULT_DMG_BOOST:
        oss << "慶雲光覆儀祷: 与ダメージ +" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    //敵のバフ・デバフ
    case  DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN:
        oss << "DEBUFFID_SILVERMANESOLDIER_DEF_BOOST_DOWN value" << buff.value << "duration " << buff.duration;
        break;
    case BUFFID_SILVERMANECANNONEER_SUPPORT:
        oss << "BUFFID_SILVERMANECANNONEER_SUPPORT";
        break;
    case DEBUFFID_SILVERMANEGUNNER_BLEED:
        oss << "出血: 最大HPの" << buff.value << "%ダメージ" << "残り" <<buff.duration << "ターン"; 
        break;
    //光円錐
    case BUFFID_SOMETHINGIRREPLACEABLE_DMG_UP:
        oss << "クラーラ餅: 与ダメージ+" << buff.value * 100 << "%。" << "残り" << buff.duration << "ターン";
        break;
    default:
        break;
    }

    return oss.str();
}
