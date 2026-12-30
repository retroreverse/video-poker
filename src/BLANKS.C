/***************************************************************************
 *   BLANKS.C                                                              *
 *                                                                         *
 *   Room in the string ring for a text that is still to be made.          *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

char *
#ifdef GCWINNT
blank_text(                        /* an empty string with room for more     */
unsigned short length)
#else
blank_text(                        /* an empty string with room for more     */
unsigned length)
#endif
{
     char *p;
     char *s;

     p=s=spr2("%*s",length > 2048 ? 2048 : length,"");
     while (length-- > 0) {
          *p++='\0';
     }
     return(s);
}
