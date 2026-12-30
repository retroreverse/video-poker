
/***************************************************************************
 *   JOINLINE.C                                                             *
 *                                                                          *
 *   Takes out the line ends within a paragraph.                            *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

void
join_lines(                        /* a line end is kept only after a        */
char *text)                        /*   punctuation mark                     */
{
     char *p;
#ifdef GCWINNT
     short stop;
#else
     int stop;
#endif

     p=text;
     while (*p) {
          if (*p == '\n' || *p == '\r') {
               movmem(p+1,p,strlen(p));
          }
          else if (isspace(*p)) {
               p++;
          }
          else {
               break;
          }
     }
     stop=1;
     for (p=text ; *p ; p++) {
          switch (*p) {
          case '\n':
               if (stop) {
                    *p='\r';
               }
               else {
                    *p=' ';
               }
               break;
          }
          if (isprint(*p)) {
               stop=ispunct(*p);
          }
     }
}
