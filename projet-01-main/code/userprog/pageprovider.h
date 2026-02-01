
#ifndef PAGEPROVIDER_H
#define PAGEPROVIDER_H

#include "copyright.h"
#include "bitmap.h"

//----------------------------------------------------------------------
// PageProvider
//      Manages the allocation of physical pages.
//      Uses a BitMap where each bit corresponds to a physical page.
//----------------------------------------------------------------------

class PageProvider:public dontcopythis
{
  public:
    PageProvider(int numPages);   // Initialize the page provider with
                                  // numPages physical pages
    ~PageProvider();              // De-allocate the page provider

    int GetEmptyPage();           // Get a free physical page number and
                                  // initialize its content to 0.
                                  // Returns -1 if no page is available.
    void ReleasePage(int num);    // Release a page obtained previously
                                  // by GetEmptyPage
    int NumAvailPage();          

  private:
    BitMap *pageMap;              // Bitmap to track page allocation
    int numPages;                
};

#endif // PAGEPROVIDER_H

