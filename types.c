#include <stdio.h>
#include "types.h"

void displayPage(Page p)
{
    printf("[%d] %s (%s)\n", p.id, p.title, p.url);
}

void displayDownload(Download d)
{
    printf("[%d] %s - %d MB\n", d.id, d.fileName, d.sizeMB);
}
