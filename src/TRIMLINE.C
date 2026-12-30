
/***************************************************************************
 *   TRIMLINE.C                                                             *
 *                                                                          *
 *   Takes out indentation and the blanks at the ends of lines.             *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

void
trim_lines(                        /* cut what comes before the first letter */
char *text)                        /*   and the blanks at the end of lines   */
{
     char c;
     char *p;
     char *start;                  /* where the line starts                  */
     char *blank;                  /* the last blanks start here             */
#ifdef GCWINNT
     short inside;                 /* 1 = has seen a letter or digit         */
#else
     int inside;                   /* 1 = has seen a letter or digit         */
#endif

     inside=0;
     p=text;
     start=p;
     blank=NULL;
     for (;;) {
          c=*p;
          if (c == '\r' || c == '\n' || c == '\0') {
               if (!inside) {
                    movmem(p,start,strlen(p)+1);
                    p=start;
               }
               else if (blank) {
                    movmem(p,blank,strlen(p)+1);
                    p=blank;
               }
               if (c == '\0') {
                    break;
               }
               start=p+1;
               inside=0;
               blank=NULL;
          }
          else if (inside) {
               if (isalnum(c)) {
                    blank=NULL;
               }
               else if (c == ' ' && blank == NULL) {
                    blank=p;
               }
          }
          else if (isalnum(c)) {
               if (blank) {
                    movmem(blank,start,strlen(blank)+1);
                    p=start;
                    blank=NULL;
               }
               inside=1;
          }
          else if (c == ' ') {
               blank=p+1;
          }
          p++;
     }
}
