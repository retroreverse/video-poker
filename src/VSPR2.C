#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   VSPR2.C                                                               *
 *                                                                         *
 *   The text ring of Video Poker. vspr2() formats text into a ring of      *
 *   string space, so that several results can be alive at once (as        *
 *   arguments of one call).                                               *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   VSPR2.C                                                               *
 *                                                                         *
 *   The text ring of Video Poker.  vspr2() formats text into a ring of     *
 *   string space, so that several results can be alive at once (as        *
 *   arguments of one call).                                               *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"

#ifdef GCWINNT
static char* ring = NULL;      /* start of the 4096-byte ring          */
static char* cur;              /* where the next string will go        */
static short used;             /* bytes of the ring already handed out */
#else
static char* cur;       /* where the next string will go        */
static char* ring;      /* start of the 4096-byte ring          */
static int used;        /* bytes of the ring already handed out */
#endif

/*
Formats text printf-style into the ring and returns it.  The ring is
4096 bytes, allocated on the first call.  Each result takes its length plus
the end byte; when more than 2048 bytes are in use the next result starts
again at the front.
*/
char* vspr2(            /* vprintf into the string ring         */
            char* fmt,  /*   printf-style format                */
            va_list ap) /*   the caller's arguments             */
{
  char* p;
#ifdef GCWINNT
  short n;
#else
  int n;
#endif

  /* the registration guard runs on every text */
  regguard();
  /* first call: get the ring of 4096 bytes */
  if (ring == NULL) {
    ring = alcmem(0x1000);
    cur = ring;
    used = 0;
  }
  /* the text will start here */
  p = cur;
  /* format it, with its end mark */
  n = vsprintf(cur, fmt, ap) + 1;
  used += n;
  /* more than half the ring used: start over at the top */
  if (used > 0x800) {
    cur = ring;
    used = 0;
  } else {
    /* otherwise the next text follows this one */
    cur += n;
  }
  return (p);
}
