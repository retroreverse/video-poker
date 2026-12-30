#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   REGCHECK.C                                                              *
 *                                                                         *
 *   Registration check for Video Poker. regcheck() decides whether         *
 *   this copy is registered: it builds a text from the module name,       *
 *   its version, an edition, the registration number of the BBS and       *
 *   the host name, takes the digest of it (SHA.C), makes an eight-     *
 *   character key from that (regkey()) and compares it with the           *
 *   activation code the sysop typed into the ACTCOD option.               *
 *   regguard() is called from the output routines and puts the copy       *
 *   back into demo state when the state words do not fit together.        *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   REGCHECK.C                                                              *
 *                                                                         *
 *   Registration check for Video Poker.  regcheck() decides whether       *
 *   this copy is registered: it builds a text from the module name,       *
 *   its version, an edition, the registration number of the BBS and       *
 *   the host name, takes the digest of it (SHA.C), makes an eight-     *
 *   character key from that (regkey()) and compares it with the           *
 *   activation code the sysop typed into the ACTCOD option.               *
 *   regguard() is called from the output routines and puts the copy       *
 *   back into demo state when the state words do not fit together.        *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#define REGCHECK_C
#include "SFALIB.H"

#ifdef GCWINNT
/*--- the file's variables, in data-layout order --------------------------*/
#else
/*--- the file's variables, in data-layout order ---------------------------*/
#endif

static long regsalt = 226075982L;   /* first part of the text           */
#ifdef GCWINNT
static char regbuf[9];              /* the key regkey() made            */
#else
static char regbuf[9] = {0};        /* the key regkey() made            */
#endif
static int* regflagp = NULL;        /* the state word: 1 = undecided,   */
                                    /*   2 = registered                 */
static int regseeds[3] = {0, 2, 8}; /* editions a key can name          */
int regdemo = 1;                    /* 1 = not registered (demo limits) */
int regedition = 0;                 /* edition: player limit, 0 = none  */
static char regcode[9];             /* activation code from the option  */
static int regflags;                /* what regflagp points at          */
static HMCVFILE regmb;              /* message file of the module       */
char* vertxt;                       /* version text of the module       */

/*
Makes the key of a digest: letters A to Z in positions 0, 5, 6 and 7 (I
becomes J and O becomes P, so the key cannot be misread), digits in
positions 1 to 4.  The digest is rotated by 4 bits after each character.

Returns regbuf.
*/
char* regkey(                     /* make the key of a digest          */
             unsigned long value) /*   the digest's first word         */
{
  int i, n;
  unsigned long low;
  unsigned char c;

  setmem(regbuf, 9, 0);
  for (i = 0; i < 8; ++i) {
    n = value & 255;
    switch (i) {
      case 0:
      case 5:
      case 6:
      case 7:
        /* a letter; I and O are replaced by J and P */
        c = n % 26L + 'A';
        switch (c) {
          case 'O':
            c = 'P';
            break;
          case 'I':
            c = 'J';
            break;
        }
        regbuf[i] = c;
        break;
      default:
        /* positions 1 to 4: a digit */
        regbuf[i] = n % 10L + '0';
        break;
    }
    low = value & 15;
    value >>= 4;
    value |= low << 28;
  }
  return (regbuf);
}

/*
Checks the registration of the module and sets the state words.  messages
lists the options that go into the key: the activation code first, then any
others, 0 at the end.  With lookup the version text is read from the .MDF
file instead of the caller's vertxt.  The code is compared with the key of
each edition in regseeds[]; the edition that fits is kept.

Returns the open message file of the module (NULL when the BBS has no
registration number).
*/
HMCVFILE regcheck(            /* check the registration                */
               char* name,    /*   module name (file base name)        */
               int* messages, /*   options that go into the key        */
               int lookup)    /*   1 = version text from the .MDF file */
{
  int edition;
  int i;
  char* entered;
  long serial;
  unsigned long digest;

  /* nothing decided yet: a demo copy */
  regflags = 0;
  regmb = NULL;
  regflagp = &regflags;
  *regflagp |= 1;
  regdemo = 1;
  regedition = 0;
  clrprf();
  if (lookup) {
    vertxt = alcdup(scnmdf(mdfname, "Agent version:"));
  }
  if ((serial = atol(bturno)) != 0) {
    regmb = opnmsg(spr2("%s.MCV", name));
    /* the activation code the sysop typed, 8 characters at most */
    prfmsg(messages[0]);
    setmem(regcode, 9, 0);
    strncpy(regcode, prfbuf, 8);
#ifdef GCWINNT
    if (*(entered = regcode) == '\0') {
#else
    if (!*(entered = regcode)) {
#endif
      entered = NULL;
    }
    if (entered) {
      for (edition = 0; edition < 3; ++edition) {
        /* the text the key is made from */
        clrprf();
        prf("%s", spr2("%lu", regsalt));
        prf("%s", name);
        prf("%s", spr2("%ld", (version_number() / 100) * 100));
        prf("%d", regseeds[edition]);
        prf("%s", spr2("%08lu", serial));
        prf("%s", hostname);
        i = 0;
        while (messages[++i]) {
          prfmsg(messages[i]);
        }
        upper_text(prfbuf);
        digest = sha_first_word(strlen(prfbuf), prfbuf);
        if (sameas(regkey(digest), entered)) {
          /* registered, for this edition */
          set_edition(&regseeds[edition], 0);
          *regflagp &= ~1;
          break;
        }
      }
    }
  }
  clrprf();
  /* fill the table of random numbers */
  rndnext(-1L);
  return (regmb);
}

/*
Finds the edition an activation code is good for, without changing the
state.  Nothing in the module calls it.

Returns the edition, or -1.
*/
int find_key_edition(               /* edition of an activation code   */
                     char* name,    /*   module name                   */
                     char* entered) /*   activation code               */
{
  int edition;
  int result = -1;
  long serial;
  unsigned long digest;

  if ((serial = atol(bturno)) != 0 && entered) {
    for (edition = 0; edition < 3; ++edition) {
      clrprf();
      prf("%s", spr2("%lu", regsalt));
      prf("%s", name);
      prf("%s", spr2("%ld", (version_number() / 100) * 100));
      prf("%d", regseeds[edition]);
      prf("%s", spr2("%08lu", serial));
      prf("%s", hostname);
      strupr(prfbuf);
      digest = sha_first_word(strlen(prfbuf), prfbuf);
      if (sameas(regkey(digest), entered)) {
        result = regseeds[edition];
        break;
      }
    }
    clrprf();
  }
  return (result);
}

/*
Marks the copy as registered for an edition, while regcheck() has not
finished (bit 0 of the state word).
*/
void set_edition(              /* mark the copy as registered          */
                 int* edition, /*   the edition                        */
                 int clear)    /*   1 = the check is finished          */
{
  if (*regflagp & 1) {
    regdemo = 0;
    regedition = *edition;
    *regflagp |= 2;
    if (clear) {
      *regflagp &= ~1;
    }
  }
}

/*
The guard.  A state word of 1 (undecided) must go with the demo state and
no edition, and 2 with a registered copy.  Anything else makes the copy a
demo again.
*/
void regguard(void) /* back to a demo if the state is off   */
{
  if (regflagp) {
    if (*regflagp == 1) {
      if (regdemo && !regedition) {
        return;
      }
    } else if (*regflagp == 2) {
      return;
    }
  }
  regdemo = 1;
}
