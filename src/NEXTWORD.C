
/***************************************************************************
 *   NEXTWORD.C                                                             *
 *                                                                          *
 *   Reads a word of a command line, like the host's cnc routines.          *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

int
next_word(                         /* does this come next?  Then skip it.    */
char *word)
{
#ifdef GCWINNT
     if (next_char()) {
          if (sameto(word,nxtcmd)) {
               nxtcmd+=strlen(word);
               return(1);
          }
#else
     if (next_char() && sameto(word,nxtcmd)) {
          nxtcmd+=strlen(word);
          return(1);
#endif
     }
     return(0);
}
