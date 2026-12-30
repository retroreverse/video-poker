/***************************************************************************
 *   ISONLINE.C                                                            *
 *                                                                         *
 *   Is there a user on a channel?                                         *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

int
is_online(                         /* also makes him the "other user"        */
int chan,
int hidden)                        /*   1 = invisible users count as well    */
{
     if (chan >= 0 && usroff(chan)->usrcls > SUPIPG &&
         isuidc(uacoff(chan)->userid[0]) &&
         (hidden || !(usroff(chan)->flags&INVISB))) {
          set_other(chan);
          return(1);
     }
     return(0);
}
