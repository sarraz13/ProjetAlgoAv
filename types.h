#ifndef TYPES_H_INCLUDED
#define TYPES_H_INCLUDED

typedef struct Page {
    int id;
    char url[100];
    char title[50];
} Page;

typedef struct Download {
    int id;
    char fileName[50];
    int sizeMB;
} Download;

void displayPage(Page p);          // recommended by the PDF
void displayDownload(Download d);  // (implemented in types.c)



#endif // TYPES_H_INCLUDED
