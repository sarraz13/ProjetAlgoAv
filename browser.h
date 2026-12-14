#ifndef BROWSER_H_INCLUDED
#define BROWSER_H_INCLUDED
#include "stack.h"
#include "queue.h"

/* Whole state of the mini browser, grouped to avoid global variables. */
typedef struct Browser {
    Page  currentPage;      // page currently displayed
    int   hasCurrent;       // 0 before the first visit, 1 afterwards
    stack backStack;        // pages visited before the current one
    stack forwardStack;     // pages we can go forward to after a Back
    queue downloadQueue;    // downloads waiting to be processed
    int   nextPageId;       // id given to the next visited page
    int   nextDownloadId;   // id given to the next requested download
} Browser;

void initBrowser(Browser *b);
void freeBrowser(Browser *b);

/* menu actions */
void visitPage(Browser *b, Page p);
void goBack(Browser *b);
void goForward(Browser *b);
void requestDownload(Browser *b, Download d);
void processDownload(Browser *b);
void displayState(Browser *b);

/* extra menu actions */
void clearHistory(Browser *b);
void cancelLastDownload(Browser *b);

/* menu loop */
void simulateBrowser(void);

#endif // BROWSER_H_INCLUDED
