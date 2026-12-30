/***************************************************************************
 *   SETOTHER.C                                                            *
 *                                                                         *
 *   Points the host's othusn, othusp and othuap at a channel.             *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

void
set_other(
int chan)
{
     othusn=chan;
     othusp=usroff(othusn);
#ifndef GCWINNT
#ifdef WG12
     othexp=extoff(othusn);
#endif
#endif
     othuap=uacoff(othusn);
}
