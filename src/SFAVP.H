/***************************************************************************
 *   SFAVP.H                                                               *
 *                                                                         *
 *   Progressive Video Poker (Soft Arts Ltd.): records, state and the      *
 *   routines of the three units SFAVP.C, VPPLAY.C and VPCS.C.             *
 ***************************************************************************/
#ifdef GCWINNT
#ifndef SFAVP_H
#define SFAVP_H

#include "SFAVPM.H"                /* message and option numbers             */

#define HANDSIZ  5                 /* cards in a hand                        */
#define DECKSIZ  52                /* cards in the deck                      */
#define NHANDS   10                /* kinds of hands, from "Nothing"         */
#define NHIST    5                 /* games remembered for each player       */
#define NWINNERS 3                 /* jackpot winners remembered             */
#define MAXCRED  1000000000L       /* highest amount of an option            */
#define TEXTMAX  2048              /* longest text of the string ring        */

/* kinds of hands: index of handname[], odds[] and payoff[] */
#define NOTHING  0
#define JACKS    1
#define TWOPAIR  2
#define THREE    3
#define STRAIGHT 4
#define FLUSH    5
#define FULLHSE  6
#define FOUR     7
#define STRFLSH  8
#define ROYAL    9

struct game {                      /* one game a player has played           */
     short date;                   /* +00  DOS date, 0 = never played        */
     short time;                   /* +02  DOS time                          */
     long bet;                     /* +04  credits bet                       */
     short before[HANDSIZ];        /* +08  the cards as dealt                */
     short after[HANDSIZ];         /* +12  the cards after the draw          */
     long won;                     /* +1C  credits won                       */
};

struct player {                    /* a player's record in SFAVP.DAT         */
     char userid[UIDSIZ];          /* +000 key of the record                 */
     long totbet;                  /* +020 credits bet so far                */
     long totwon;                  /* +024 credits won so far                */
     struct game history[NHIST];   /* +028 the last games, latest first      */
     short cardback;               /* +0C8 back of the cards (Client/Server) */
     long bet;                     /* +0CC the present bet                   */
     char spare[284];              /* +0D0                                   */
     short options;                /* +1EC OPT_ flags                        */
};

#define OPT_IBM   1                /* show the IBM suit symbols              */
#define OPT_NEW   6                /* what a new record starts with          */

struct control {                   /* the module's own record in SFAVP.DAT   */
     char userid[UIDSIZ];          /* +000 "@key"                            */
     long jackpot;                 /* +020 the progressive jackpot           */
     long totbet;                  /* +024 credits bet by everyone           */
     long totwon;                  /* +028 credits won by everyone           */
     long games;                   /* +02C games played                      */
     long hands[NHANDS];           /* +030 how often each hand came up       */
     char winner[NWINNERS][UIDSIZ];/* +058 who won the jackpot, latest first */
     long amount[NWINNERS];        /* +0B4   how much                        */
     short windate[NWINNERS];      /* +0C0   and when                        */
     char spare[298];              /* +0C6                                   */
};

struct session {                   /* what is kept for each channel          */
     struct player plr;            /* +000 the player's record               */
     short hand[HANDSIZ];          /* +1F0 the hand; negative = kept         */
     short deck[DECKSIZ];          /* +1FA the shuffled deck                 */
     short cardsleft;              /* +262 cards not yet dealt               */
     short state;                  /* +264 ST_ flags                         */
     long newjackpot;              /* +268 jackpot waiting for a "Y"         */
     char resetid[UIDSIZ];         /* +26C player to reset, waiting for "Y"  */
     char dfltchr;                 /* +28A default answer of the question    */
};

#define ST_BET     0x01            /* has made a bet                         */
#define ST_DEALT   0x02            /* has five cards, may draw               */
#define ST_JACKPOT 0x04            /* this game can win the jackpot          */
#define ST_CLIENT  0x08            /* the client program is running          */
#define ST_RESET   0x10            /* asked: reset a player?                 */
#define ST_CONFIRM 0x20            /* asked: confirm the bet?                */
#define ST_ASKED   0x40            /* need not confirm bets any more         */
#define ST_NEWJACK 0x80            /* asked: change the jackpot?             */

/* VRFYBETS */
#define VERIFY_NO     0
#define VERIFY_ALWAYS 1
#define VERIFY_ONCE   2

/* recevt(): what to note in the history */
#define EVT_BET  0
#define EVT_WON  1

/* conditions, as every unit of the module spells them */
#define IS_MASTER()     ((usrptr->flags&MASTER) ? 1 : 0)
#define IS_CLIENT()     ((usrptr->flags&ISGCSU) ? 1 : 0)
#define WAS_CLIENT()    ((usrptr->flags&WSGCSU) ? 1 : 0)
#define YEAR(date)      ((((date)>>9)&127)+1980)

/* the module's data (SFAVP.C) */
extern char mdfname[];
extern char ctlkey[];              /* key of the control record              */
extern struct module vpmod;
extern char *handname[];
extern long odds[];                /* games per hand, for the payoff table   */

extern char *hostname;             /* the host it is made for                */
extern int modstt;                 /* the module's number                    */
extern int dsplom;                 /* DSPLOM: greet users at log-on          */
extern int gbldbt;                 /* GBLDBT: may play on into debt          */
extern int prgpot;                 /* PRGPOT: there is a jackpot             */
extern int prgpct;                 /* PRGPCT: percent of a bet it grows by   */
extern int brqinc;                 /* BRQINC: only qualifying bets add to it */
extern int vrfybets;               /* VRFYBETS                               */
extern short payoff[];             /* PAYOFF1-9: what each hand pays         */
extern long minbet;                /* MINBET                                 */
extern long maxbet;                /* MAXBET                                 */
extern long recamt;                /* RECAMT: wins to show on the console    */
extern long prgisv;                /* PRGISV: what the jackpot starts with   */
extern long prgbrq;                /* PRGBRQ: bet needed to win it           */
extern long prgfix;                /* PRGFIX: credits it grows by            */
extern char *acskey;               /* ACSKEY: key needed to play             */
extern char *exclconf;             /* EXCLCONF: key that need not confirm    */
extern struct control *ctl;        /* the control record                     */
extern struct player *plr;         /* record of the present user             */
extern struct player *tmpplr;      /*   and of another player                */
extern void *sessions;             /* the sessions of all channels           */
extern struct session *ses;        /* session of the present user            */
extern HMCVFILE vpmb;
extern DFAFILE *vpdat;
extern char *globword;             /* VPGLOBAL: the global command           */

/* SFAVP.C */
extern void EXPORT redraw(void);
extern void EXPORT dspwin(int hand,long won,long jack);

/* VPPLAY.C */
extern int EXPORT vpslr(void);
extern void EXPORT vphup(void);
extern struct session * EXPORT othvpp(int chan);
extern void EXPORT curvpp(int chan);
extern void EXPORT clrvpp(void);
extern int EXPORT maxplr(void);
extern int EXPORT nusers(void);
extern int EXPORT betok(long bet);
extern void EXPORT play(void);
extern void EXPORT newdeck(void);
extern void EXPORT deal(void);
extern int EXPORT dealcard(void);
extern void EXPORT shuffle(void);
extern long EXPORT jackpot(void);
extern void EXPORT recevt(int event,long amount);
extern void EXPORT updusr(void);
extern void EXPORT updctl(void);
extern int EXPORT drwcds(void);
extern int EXPORT ckhand(void);
extern int EXPORT suitv(int card);
extern int EXPORT facev(int card);
extern int EXPORT usrxst(char *userid);
extern struct player * EXPORT newvp(char *userid);
extern void EXPORT vpreset(int chan);

/* VPCS.C */
extern void EXPORT initcs(void);

#endif
#else
#ifndef SFAVP_H
#define SFAVP_H

#include "SFAVPM.H"                /* message and option numbers             */

#define HANDSIZ  5                 /* cards in a hand                        */
#define DECKSIZ  52                /* cards in the deck                      */
#define NHANDS   10                /* kinds of hands, from "Nothing"         */
#define NHIST    5                 /* games remembered for each player       */
#define NWINNERS 3                 /* jackpot winners remembered             */
#define MAXCRED  1000000000L       /* highest amount of an option            */
#define TEXTMAX  2048              /* longest text of the string ring        */

/* kinds of hands: index of handname[], odds[] and payoff[] */
#define NOTHING  0
#define JACKS    1
#define TWOPAIR  2
#define THREE    3
#define STRAIGHT 4
#define FLUSH    5
#define FULLHSE  6
#define FOUR     7
#define STRFLSH  8
#define ROYAL    9

struct game {                      /* one game a player has played           */
     int date;                     /* +00  DOS date, 0 = never played        */
     int time;                     /* +02  DOS time                          */
     long bet;                     /* +04  credits bet                       */
     int before[HANDSIZ];          /* +08  the cards as dealt                */
     int after[HANDSIZ];           /* +12  the cards after the draw          */
     long won;                     /* +1C  credits won                       */
};

struct player {                    /* a player's record in SFAVP.DAT         */
     char userid[UIDSIZ];          /* +000 key of the record                 */
     long totbet;                  /* +01E credits bet so far                */
     long totwon;                  /* +022 credits won so far                */
     struct game history[NHIST];   /* +026 the last games, latest first      */
     int cardback;                 /* +0C6 back of the cards (Client/Server) */
     long bet;                     /* +0C8 the present bet                   */
     char spare[300];              /* +0CC                                   */
     int options;                  /* +1F8 OPT_ flags                        */
};

#define OPT_IBM   1                /* show the IBM suit symbols              */
#define OPT_NEW   6                /* what a new record starts with          */

struct control {                   /* the module's own record in SFAVP.DAT   */
     char userid[UIDSIZ];          /* +000 "@key"                            */
     long jackpot;                 /* +01E the progressive jackpot           */
     long totbet;                  /* +022 credits bet by everyone           */
     long totwon;                  /* +026 credits won by everyone           */
     long games;                   /* +02A games played                      */
     long hands[NHANDS];           /* +02E how often each hand came up       */
     char winner[NWINNERS][UIDSIZ];/* +056 who won the jackpot, latest first */
     long amount[NWINNERS];        /* +0B0   how much                        */
     int windate[NWINNERS];        /* +0BC   and when                        */
     char spare[312];              /* +0C2                                   */
};

struct session {                   /* what is kept for each channel          */
     struct player plr;            /* +000 the player's record               */
     int hand[HANDSIZ];            /* +1FA the hand; negative = kept         */
     int deck[DECKSIZ];            /* +204 the shuffled deck                 */
     int cardsleft;                /* +26C cards not yet dealt               */
     int state;                    /* +26E ST_ flags                         */
     long newjackpot;              /* +270 jackpot waiting for a "Y"         */
     char resetid[UIDSIZ];         /* +274 player to reset, waiting for "Y"  */
     char dfltchr;                 /* +292 default answer of the question    */
};

#define ST_BET     0x01            /* has made a bet                         */
#define ST_DEALT   0x02            /* has five cards, may draw               */
#define ST_JACKPOT 0x04            /* this game can win the jackpot          */
#define ST_CLIENT  0x08            /* the client program is running          */
#define ST_RESET   0x10            /* asked: reset a player?                 */
#define ST_CONFIRM 0x20            /* asked: confirm the bet?                */
#define ST_ASKED   0x40            /* need not confirm bets any more         */
#define ST_NEWJACK 0x80            /* asked: change the jackpot?             */

/* VRFYBETS */
#define VERIFY_NO     0
#define VERIFY_ALWAYS 1
#define VERIFY_ONCE   2

/* recevt(): what to note in the history */
#define EVT_BET  0
#define EVT_WON  1

/* conditions, as every unit of the module spells them */
#define IS_MASTER()     ((usrptr->flags&MASTER) ? 1 : 0)
#define IS_CLIENT()     ((usrptr->flags&ISGCSU) ? 1 : 0)
#define WAS_CLIENT()    ((usrptr->flags&WSGCSU) ? 1 : 0)
#define YEAR(date)      ((((date)>>9)&127)+1980)

/* the module's data (SFAVP.C) */
extern char mdfname[];
extern char ctlkey[];              /* key of the control record              */
extern struct module vpmod;
extern char *handname[];
extern long odds[];                /* games per hand, for the payoff table   */

extern char *hostname;             /* the host it is made for                */
extern int modstt;                 /* the module's number                    */
extern int dsplom;                 /* DSPLOM: greet users at log-on          */
extern int gbldbt;                 /* GBLDBT: may play on into debt          */
extern int prgpot;                 /* PRGPOT: there is a jackpot             */
extern int prgpct;                 /* PRGPCT: percent of a bet it grows by   */
extern int brqinc;                 /* BRQINC: only qualifying bets add to it */
extern int vrfybets;               /* VRFYBETS                               */
extern int payoff[];               /* PAYOFF1-9: what each hand pays         */
extern long minbet;                /* MINBET                                 */
extern long maxbet;                /* MAXBET                                 */
extern long recamt;                /* RECAMT: wins to show on the console    */
extern long prgisv;                /* PRGISV: what the jackpot starts with   */
extern long prgbrq;                /* PRGBRQ: bet needed to win it           */
extern long prgfix;                /* PRGFIX: credits it grows by            */
extern char *acskey;               /* ACSKEY: key needed to play             */
extern char *exclconf;             /* EXCLCONF: key that need not confirm    */
extern struct control *ctl;        /* the control record                     */
extern struct player *plr;         /* record of the present user             */
extern struct player *tmpplr;      /*   and of another player                */
extern void *sessions;             /* the sessions of all channels           */
extern struct session *ses;        /* session of the present user            */
extern HMCVFILE vpmb;
extern DFAFILE *vpdat;
extern char *globword;             /* VPGLOBAL: the global command           */

/* SFAVP.C */
extern void EXPORT redraw(void);
extern void EXPORT dspwin(int hand,long won,long jack);

/* VPPLAY.C */
extern int EXPORT vpslr(void);
extern void EXPORT vphup(void);
extern struct session * EXPORT othvpp(int chan);
extern void EXPORT curvpp(int chan);
extern void EXPORT clrvpp(void);
extern int EXPORT maxplr(void);
extern int EXPORT nusers(void);
extern int EXPORT betok(long bet);
extern void EXPORT play(void);
extern void EXPORT newdeck(void);
extern void EXPORT deal(void);
extern int EXPORT dealcard(void);
extern void EXPORT shuffle(void);
extern long EXPORT jackpot(void);
extern void EXPORT recevt(int event,long amount);
extern void EXPORT updusr(void);
extern void EXPORT updctl(void);
extern int EXPORT drwcds(void);
extern int EXPORT ckhand(void);
extern int EXPORT suitv(int card);
extern int EXPORT facev(int card);
extern int EXPORT usrxst(char *userid);
extern struct player * EXPORT newvp(char *userid);
extern void EXPORT vpreset(int chan);

/* VPCS.C */
extern void EXPORT initcs(void);

#endif
#endif
