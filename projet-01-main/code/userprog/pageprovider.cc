#include "copyright.h"
#include "system.h"
#include "pageprovider.h"
#include "machine.h"
#include <cstring>

//----------------------------------------------------------------------
// PageProvider::PageProvider
//      Initialize the page provider with numPages physical pages.
//      All pages are initially free.
//----------------------------------------------------------------------

PageProvider::PageProvider(int nPages)
{
    numPages = nPages;
    pageMap = new BitMap(nPages);
}

//----------------------------------------------------------------------
// PageProvider::~PageProvider
//      De-allocate the page provider.
//----------------------------------------------------------------------

PageProvider::~PageProvider()
{
    delete pageMap;
    pageMap = NULL;
}

//----------------------------------------------------------------------
// PageProvider::GetEmptyPage
//      Get a free physical page number and initialize its content to 0.
//      Returns -1 if no page is available.
//----------------------------------------------------------------------

int
PageProvider::GetEmptyPage()
{
    int pageNum = pageMap->Find();
    
    if (pageNum == -1) {
        // No free page available
        return -1;
    }
    
    memset(&(machine->mainMemory[pageNum * PageSize]), 0, PageSize);
    
    return pageNum;
}

//----------------------------------------------------------------------
// PageProvider::ReleasePage
//      Release a page obtained previously by GetEmptyPage.
//----------------------------------------------------------------------

void
PageProvider::ReleasePage(int num)
{
    if (num >= 0 && num < numPages) {
        pageMap->Clear(num);
    }
}

//----------------------------------------------------------------------
// PageProvider::NumAvailPage
//      Return the number of available pages.
//----------------------------------------------------------------------

int
PageProvider::NumAvailPage()
{
    return pageMap->NumClear();
}

