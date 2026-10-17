#include "TheStorysNextPage.h"

TheStorysNextPage::TheStorysNextPage(int rank)
{
    id = lightcone_ID_The_Story_s_Next_Page;
    name = "The Story's Next Page";
    classkey = "TheStorysNextPage";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_REMEMBRANCE;
}