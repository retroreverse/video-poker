
/***************************************************************************
 *   NEXTCHAR.C                                                             *
 *                                                                          *
 *   The next character of a command line that is not a blank.              *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

char
next_char(void)                    /* the next one that is not a blank       */
{
     while (isspace(*nxtcmd)) {
          nxtcmd++;
     }
     return(toupper(*nxtcmd));
}
