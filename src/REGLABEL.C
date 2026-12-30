#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   REGLABEL.C                                                            *
 *                                                                         *
 *   The registration label of Video Poker. reglabel() gives the text       *
 *   shown in the start-up line: the version, then "-DEMO" when the        *
 *   copy is not registered or the edition (the player limit) when         *
 *   there is one.  version_number() gives the version as a number for     *
 *   the registration key.                                                 *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   REGLABEL.C                                                            *
 *                                                                         *
 *   The registration label of Video Poker.  reglabel() gives the text     *
 *   shown in the start-up line: the version, then "-DEMO" when the        *
 *   copy is not registered or the edition (the player limit) when         *
 *   there is one.  version_number() gives the version as a number for     *
 *   the registration key.                                                 *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"

/*
Returns the label of this copy: "1.03-DEMO" for a copy that is not
registered, "1.03-2" for a registered one with a limit of 2 players, "1.03"
for one without a limit.  The text lives in the ring of VSPR2.C, so it is
good until a few more strings are built.
*/
char* reglabel(void) /* label of this copy                   */
{
  /* a demo copy: say so in the label */
  if (regdemo) {
    return (spr2("%s-DEMO", vertxt));
  }
  /* the edition's player limit */
  if (regedition > 0) {
    return (spr2("%s-%d", vertxt, regedition));
  }
  return (spr2("%s", vertxt));
}

/*
Returns the digits of the version text as a number: 103 for "1.03".
*/
long version_number(void) /* version text as a number             */
{
  char* s;
  long n = 0;

  for (s = vertxt; *s; ++s) {
    if (isdigit(*s)) {
      n = n * 10 + (*s - '0');
    }
  }
  return (n);
}
