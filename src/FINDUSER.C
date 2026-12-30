/***************************************************************************
 *   FINDUSER.C                                                            *
 *                                                                         *
 *   Finds the channel of a user by name.                                  *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

int                                /* returns -1 if he is not on line        */
find_user(
char *userid)
{
     int i;
     int chan;

     chan=-1;
     for (i=0 ; i < nterms ; i++) {
          if (is_online(i,1) && sameas(userid,othuap->userid)) {
               chan=i;
               break;
          }
     }
     return(chan);
}
