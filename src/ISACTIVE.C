/***************************************************************************
 *   ISACTIVE.C                                                            *
 *                                                                         *
 *   Is a user past the log-on, so that he can use the module?             *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

int
is_active(                         /* is he logged on?  Sets othusn etc.     */
int chan)
{
#ifdef GCWINNT
     if (is_online(chan,1) && othusp->usrcls == ACTUSR) {
          return(1);
     }
     return(0);
#else
     return(is_online(chan,1) && othusp->usrcls == ACTUSR);
#endif
}
