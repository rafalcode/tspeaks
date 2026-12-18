/* gtat.c get selected table columns */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GBUF 4
#define CONDREALLOC(x, b, c, a, t) \
    if((x)>=((b)-1)) { \
        (b) += (c); \
        (a)=realloc((a), (b)*sizeof(t)); \
    }

typedef struct  /* tast_t table struct type */
{
    int num;
    struct tm dt;
}  tast_t;

int main( int argc, char *argv[] )
{
    if (argc != 2) {
        printf("one arg please: the file with the table data).\n"); 
        exit(EXIT_FAILURE);
    }
    int i;
    FILE *fin=fopen(argv[1], "r");

    /* so what we get here is a FILE ppoint, right? WHat;s that? It's a file descriptor
       and to pull text out of it we use fets which relies on a text buffer? */
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    // first line special
    if((nread = getline(&line, &len, fin)) != -1)
        printf("First line read OK, but ignored as it's the headers.\n"); 
    else 
        printf("Problem reading first (header) line.\n"); 

    int k=0;
    int tbuf=GBUF;
    tast_t *taarr=malloc(tbuf*sizeof(tast_t));

    int ye=0, mo=0, da=0, hr=0, mn=0; // ignoring se=0;

    while ((nread = getline(&line, &len, fin)) != -1) {
        CONDREALLOC(k, tbuf, GBUF, taarr, tast_t);
        // sscanf(line, "%s %s %i %*s", &dat, &tim, &taarr[k].num);
        // 2026-12-03 23:34:47             4         0.07
        sscanf(line, "%d-%d-%d %d:%d:%*d %d", &ye, &mo, &da, &hr, &mn, &taarr[k].num);
        taarr[k].dt.tm_year = ye;
        taarr[k].dt.tm_mon = mo;
        taarr[k].dt.tm_mday = da;
        taarr[k].dt.tm_hour = hr;
        taarr[k].dt.tm_min = mn;
        taarr[k].dt.tm_sec = 0;
        k++;
    }

    for(i=0;i<k;++i)
        printf("%d-%02d-%02d %02d:%02d:%02d = %d\n", taarr[i].dt.tm_year, taarr[i].dt.tm_mon, taarr[i].dt.tm_mday, taarr[i].dt.tm_hour, taarr[i].dt.tm_min, taarr[i].dt.tm_sec, taarr[i].num); 

    free(line);
    free(taarr);
    fclose(fin);

    return 0;
}
