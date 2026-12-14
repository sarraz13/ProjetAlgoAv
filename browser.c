#include <stdio.h>
#include <string.h>
#include "browser.h"

/* ---------- input helpers (private to this file) ---------- */

/* Reads one line into buf (at most size-1 chars) and removes the '\n'.
   If the line is longer than the buffer, the rest is discarded so it
   does not spill into the next read. Returns 0 on end of input. */
static int readLine(char *buf, int size)
{
    int c;
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    if (strchr(buf, '\n') == NULL)          // line too long: flush the rest
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Asks for a non-empty text, repeating the question if the user just
   presses Enter. */
static void readText(const char *prompt, char *buf, int size)
{
    do {
        printf("%s", prompt);
        if (!readLine(buf, size))
            return;                          // end of input
    } while (buf[0] == '\0');
}

/* Asks for an integer >= min, repeating the question on invalid input
   (letters, empty line, value too small). */
static int readInt(const char *prompt, int min)
{
    char buf[32];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof(buf)))
            return min;                      // end of input
        if (sscanf(buf, "%d %c", &value, &extra) == 1 && value >= min)
            return value;
        printf("Invalid input, please enter a whole number >= %d.\n", min);
    }
}

/* ---------- browser management ---------- */

void initBrowser(Browser *b)
{
    b->hasCurrent     = 0;
    b->backStack      = createStack();
    b->forwardStack   = createStack();
    b->downloadQueue  = createQueue();
    b->nextPageId     = 1;
    b->nextDownloadId = 1;
}

/* Releases every node of the three structures. */
void freeBrowser(Browser *b)
{
    b->backStack     = clearStack(b->backStack);
    b->forwardStack  = clearStack(b->forwardStack);
    b->downloadQueue = clearQueue(b->downloadQueue);
    b->hasCurrent    = 0;
}

/* ---------- menu actions ---------- */

/* 1. The current page (if any) goes on backStack, p becomes current,
      and the forward history is erased. */
void visitPage(Browser *b, Page p)
{
    if (b->hasCurrent)
        b->backStack = push(b->backStack, b->currentPage);
    b->currentPage = p;
    b->hasCurrent = 1;
    b->forwardStack = clearStack(b->forwardStack);   // frees the nodes

    printf("Now visiting: ");
    displayPage(b->currentPage);
}

/* 2. Current page goes on forwardStack, top of backStack becomes current. */
void goBack(Browser *b)
{
    if (isEmptyStack(b->backStack)) {
        printf("No previous page.\n");
        return;
    }
    b->forwardStack = push(b->forwardStack, b->currentPage);
    b->currentPage  = topStack(b->backStack);
    b->backStack    = pop(b->backStack);

    printf("Back to: ");
    displayPage(b->currentPage);
}

/* 3. Symmetric to goBack. */
void goForward(Browser *b)
{
    if (isEmptyStack(b->forwardStack)) {
        printf("No next page.\n");
        return;
    }
    b->backStack    = push(b->backStack, b->currentPage);
    b->currentPage  = topStack(b->forwardStack);
    b->forwardStack = pop(b->forwardStack);

    printf("Forward to: ");
    displayPage(b->currentPage);
}

/* 4. Adds a download at the end of the queue. */
void requestDownload(Browser *b, Download d)
{
    b->downloadQueue = enqueue(b->downloadQueue, d);
    printf("Download queued: ");
    displayDownload(d);
}

/* 5. Takes the first download of the queue and marks it as completed. */
void processDownload(Browser *b)
{
    Download d;
    if (isEmptyQueue(b->downloadQueue)) {
        printf("No pending download.\n");
        return;
    }
    d = frontQueue(b->downloadQueue);
    b->downloadQueue = dequeue(b->downloadQueue);

    printf("Download completed: ");
    displayDownload(d);
}

/* 6. Current page, back stack (top to bottom), forward stack (top to
      bottom) and download queue (first to last). */
void displayState(Browser *b)
{
    printf("\n----- Browser state -----\n");
    printf("Current page:\n  ");
    if (b->hasCurrent)
        displayPage(b->currentPage);
    else
        printf("(none)\n");

    printf("Back stack (%d page(s), top -> bottom):\n", stackSize(b->backStack));
    displayStack(b->backStack);

    printf("Forward stack (%d page(s), top -> bottom):\n", stackSize(b->forwardStack));
    displayStack(b->forwardStack);

    printf("Download queue (%d pending, %d MB total, first -> last):\n",
           queueSize(b->downloadQueue), totalSizeMB(b->downloadQueue));
    displayQueue(b->downloadQueue);
    printf("-------------------------\n");
}

/* 7. Extra: empties both stacks; the current page stays displayed. */
void clearHistory(Browser *b)
{
    b->backStack    = clearStack(b->backStack);
    b->forwardStack = clearStack(b->forwardStack);
    printf("History cleared.\n");
}

/* 8. Extra: removes the last requested download (tail of the queue). */
void cancelLastDownload(Browser *b)
{
    Download d;
    if (isEmptyQueue(b->downloadQueue)) {
        printf("No pending download.\n");
        return;
    }
    d = backQueue(b->downloadQueue);
    b->downloadQueue = removeLast(b->downloadQueue);

    printf("Download cancelled: ");
    displayDownload(d);
}

/* ---------- menu loop ---------- */

void simulateBrowser(void)
{
    Browser b;
    Page p;
    Download d;
    int choice;

    initBrowser(&b);

    do {
        printf("\n=== Mini Web Browser ===\n");
        printf("1. Visit a new page\n");
        printf("2. Go back to the previous page\n");
        printf("3. Go forward to the next page\n");
        printf("4. Request a download\n");
        printf("5. Process the next download\n");
        printf("6. Display browser state\n");
        printf("7. Clear history (extra)\n");
        printf("8. Cancel last download (extra)\n");
        printf("0. Quit\n");

        choice = readInt("> ", 0);
        if (feof(stdin))
            choice = 0;                      // input closed: quit cleanly

        switch (choice) {
        case 1:
            readText("URL: ", p.url, sizeof(p.url));
            readText("Title: ", p.title, sizeof(p.title));
            p.id = b.nextPageId++;
            visitPage(&b, p);
            break;
        case 2:
            goBack(&b);
            break;
        case 3:
            goForward(&b);
            break;
        case 4:
            readText("File name: ", d.fileName, sizeof(d.fileName));
            d.sizeMB = readInt("Size (MB): ", 1);
            d.id = b.nextDownloadId++;
            requestDownload(&b, d);
            break;
        case 5:
            processDownload(&b);
            break;
        case 6:
            displayState(&b);
            break;
        case 7:
            clearHistory(&b);
            break;
        case 8:
            cancelLastDownload(&b);
            break;
        case 0:
            printf("Goodbye.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    freeBrowser(&b);
}
