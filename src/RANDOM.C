#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   RANDOM.C                                                              *
 *                                                                         *
 *   Random numbers for Video Poker. A table of 55 longs is walked          *
 *   round and round; each number is made from two entries of the table    *
 *   and replaces one of them.  The table is filled from the clock the     *
 *   first time a number is asked for.                                     *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   RANDOM.C                                                              *
 *                                                                         *
 *   Random numbers for Video Poker.  A table of 55 longs is walked        *
 *   round and round; each number is made from two entries of the table    *
 *   and replaces one of them.  The table is filled from the clock the     *
 *   first time a number is asked for.                                     *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"

static int rndready = 0;          /* 1 = the table is filled            */
static int rndpos = 0;            /* next entry of the table            */
static unsigned long rndtab[55];  /* the table                          */

/*
Returns a random int from lo to hi inclusive.
*/
int rndint(        /* random int in [lo, hi]               */
           int lo, /*   lowest value                       */
           int hi) /*   highest value                      */
{
  return ((int)rndlong((long)lo, (long)hi));
}

/*
Returns a random long from lo to hi inclusive.
*/
long rndlong(         /* random long in [lo, hi]              */
             long lo, /*   lowest value                       */
             long hi) /*   highest value                      */
{
  return (rndnext(hi - lo) + lo);
}

/*
Makes the next number, from 0 to limit inclusive.  A negative limit fills
the table again first (regcheck() does so at start-up).
*/
long rndnext(            /* next random number                   */
             long limit) /*   highest value                      */
{
  int i;
  unsigned long value;

  if (!rndready || limit < 0) {
    rndready = 1;
#ifdef GCWINNT
    rndtab[0] = (0x659F1BB3L ^ now()) + 1;
#else
    rndtab[0] = (now() ^ 0x659F1BB3L) + 1;
#endif
    for (i = 1; i < 55; ++i) {
      rndtab[i] = (rotr32(rndtab[i - 1], 1) ^ rndtab[0]) + 1;
    }
    limit = limit < 0 ? -limit : limit;
  }
#ifdef GCWINNT
  value = (rndtab[rndpos] ^ rotr32(rndtab[(rndpos + 29) % 55], 1)) + 1;
#else
  value = (rotr32(rndtab[(rndpos + 29) % 55], 1) ^ rndtab[rndpos]) + 1;
#endif
  rndtab[rndpos] = value;
  rndpos = (rndpos + 1) % 55;
  return (value % (limit + 1));
}
