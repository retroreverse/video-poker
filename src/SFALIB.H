/***************************************************************************
 *   SFALIB.H                                                              *
 *                                                                         *
 *   The Soft Arts library: date and time text, registration, users,       *
 *   keys, random numbers, client programs and formatted text.  Include it *
 *   after HOST.H.                                                         *
 ***************************************************************************/
#ifdef GCWINNT
#ifndef SFALIB_H
#define SFALIB_H

#include <stdarg.h>

struct digest {                    /* SHA.C: a digest being made             */
     unsigned long h[5];           /* +00  running hash                      */
     unsigned long count[2];       /* +14  length in bits, low half first    */
     unsigned long block[16];      /* +1C  the block being filled            */
};

/* the module's own: every module of this vendor defines these */
extern char *hostname;             /* the host it is made for                */
extern int modstt;                 /* its module number                      */
extern char mdfname[];             /* its .MDF file                          */

/* REGCHECK.C, REGLABEL.C, PRODUCT.C: registration */
#ifndef REGCHECK_C                 /* (that file defines them)               */
extern char *vertxt;               /* version, "1.03"                        */
extern int regdemo;                /* 1 = no valid registration key          */
extern int regedition;             /* most users at a time, 0 = no limit     */
#endif
extern HMCVFILE regcheck(char *name,int *messages,int lookup);
extern char *regkey(unsigned long value);
extern int find_key_edition(char *name,char *entered);
extern void set_edition(int *edition,int clear);
extern void regguard(void);
extern char *reglabel(void);
extern long version_number(void);
extern void show_product_line(char *name);

/* DATETIME.C: text of the present date and time */
extern char *date_text(short style);
extern char *time_text(short style);
extern char *weekday_text(short style);

/* SPR2.C, VSPR2.C, MSGUTIL.C, ERRMSG.C, UPTEXT.C: text */
extern char *spr2(char *fmt,...);
extern char *vspr2(char *fmt,va_list args);
extern void vprf(char *fmt,va_list args);
extern void vprfmsg(int msg,va_list args);
extern void fatalmsg(char *fmt,...);
extern char *upper_text(char *s);

/* ISACTIVE.C, ISONLINE.C, SETOTHER.C, FINDUSER.C: other users */
extern int is_active(int chan);
extern int is_online(int chan,int hidden);
extern void set_other(int chan);
extern int find_user(char *userid);

/* BLANKS.C, NEXTCHAR.C, NEXTWORD.C: more text */
extern char *blank_text(unsigned short length);
extern char next_char(void);
extern int next_word(char *word);

/* KEYS.C: keys, with "*" (even for a Sysop) and "!" (must not have it) */
extern int has_msg_key(int msg);
extern int has_key(char *key);
extern int has_own_msg_key(int msg);
extern int has_own_key(char *key);
extern char *key_name(char *key);
extern void check_key(char *key,char *option);

/* AGENT.C: the requests of client programs */
extern char *reqbuf;               /* copy of the data of a request          */
extern int reqbufsize;
extern int reqdirection;           /* the request: GCEQ and so on,           */
extern struct saunam *reqsau;      /*   its full name,                       */
extern char *reqname;              /*   the name in developer form,          */
extern unsigned short reqlen;      /*   and the data that came with it       */
extern char *reqdata;
extern unsigned short rsplen;      /* the reply, REPLY_TEXT = a string       */
extern char *rspdata;
extern struct flddef *rspfda;      /* its field descriptions, NULL = none    */
extern void agent_read(int direction,struct saunam *name);
extern void agent_write(struct saunam *name,unsigned short length,void *value);
extern void agent_done(void);
extern void abort(void);
extern void begin_reply(void);
extern int EXPORT hdlread(void);   /* every module with a client has these   */
extern int EXPORT hdlwrite(void);

#define REPLY_TEXT 0xFFFF

/* REPLCODE.C, JOINLINE.C, CLIENTXT.C, TRIMLINE.C: text for client programs */
extern void put_reply_code(int code);
extern void join_lines(char *text);
extern void client_text(char *text);
extern void trim_lines(char *text);

/* RANDOM.C: random numbers */
extern int rndint(int low,int high);
extern long rndlong(long low,long high);
extern long rndnext(long limit);

/* ROTATE.C: rotate the bits of a number */
extern unsigned long rotr32(unsigned long value,short count);
extern unsigned long rotl32(unsigned long value,short count);
extern unsigned short rotr16(unsigned short value,short count);
extern unsigned short rotl16(unsigned short value,short count);
extern unsigned char rotr8(unsigned char value,short count);
extern unsigned char rotl8(unsigned char value,short count);

/* SHA.C: the digest that a registration key is made of */
extern unsigned long sha_first_word(short length,char *text);
extern void sha_init(struct digest *d);
extern void sha_update(struct digest *d,short length,char *text);
extern void sha_transform(struct digest *d);
extern void sha_final(struct digest *d);
extern void sha_swap_words(unsigned long *data,short length);

#endif
#else
#ifndef SFALIB_H
#define SFALIB_H

#include <stdarg.h>

struct digest {                    /* SHA.C: a digest being made             */
     unsigned long h[5];           /* +00  running hash                      */
     unsigned long count[2];       /* +14  length in bits, low half first    */
     unsigned long block[16];      /* +1C  the block being filled            */
};

/* the module's own: every module of this vendor defines these */
extern char *hostname;             /* the host it is made for                */
extern int modstt;                 /* its module number                      */
extern char mdfname[];             /* its .MDF file                          */

/* REGCHECK.C, REGLABEL.C, PRODUCT.C: registration */
#ifndef REGCHECK_C                 /* (that file defines them)               */
extern char *vertxt;               /* version, "1.03"                        */
extern int regdemo;                /* 1 = no valid registration key          */
extern int regedition;             /* most users at a time, 0 = no limit     */
#endif
extern HMCVFILE regcheck(char *name,int *messages,int lookup);
extern char *regkey(unsigned long value);
extern int find_key_edition(char *name,char *entered);
extern void set_edition(int *edition,int clear);
extern void regguard(void);
extern char *reglabel(void);
extern long version_number(void);
extern void show_product_line(char *name);

/* DATETIME.C: text of the present date and time */
extern char *date_text(int style);
extern char *time_text(int style);
extern char *weekday_text(int style);

/* SPR2.C, VSPR2.C, MSGUTIL.C, ERRMSG.C, UPTEXT.C: text */
extern char *spr2(char *fmt,...);
extern char *vspr2(char *fmt,va_list args);
extern void vprf(char *fmt,va_list args);
extern void vprfmsg(int msg,va_list args);
extern void fatalmsg(char *fmt,...);
extern char *upper_text(char *s);

/* ISACTIVE.C, ISONLINE.C, SETOTHER.C, FINDUSER.C: other users */
extern int is_active(int chan);
extern int is_online(int chan,int hidden);
extern void set_other(int chan);
extern int find_user(char *userid);

/* BLANKS.C, NEXTCHAR.C, NEXTWORD.C: more text */
extern char *blank_text(unsigned length);
extern char next_char(void);
extern int next_word(char *word);

/* KEYS.C: keys, with "*" (even for a Sysop) and "!" (must not have it) */
extern int has_msg_key(int msg);
extern int has_key(char *key);
extern int has_own_msg_key(int msg);
extern int has_own_key(char *key);
extern char *key_name(char *key);
extern void check_key(char *key,char *option);

/* AGENT.C: the requests of client programs */
extern char *reqbuf;               /* copy of the data of a request          */
extern unsigned reqbufsize;
extern int reqdirection;           /* the request: GCEQ and so on,           */
extern struct saunam *reqsau;      /*   its full name,                       */
extern char *reqname;              /*   the name in developer form,          */
extern unsigned reqlen;            /*   and the data that came with it       */
extern char *reqdata;
extern unsigned rsplen;            /* the reply, REPLY_TEXT = a string       */
extern char *rspdata;
extern void agent_read(int direction,struct saunam *name);
extern void agent_write(struct saunam *name,unsigned length,void *value);
extern void agent_done(void);
extern void agent_abort(void);
extern void begin_reply(void);
extern int EXPORT hdlread(void);   /* every module with a client has these   */
extern int EXPORT hdlwrite(void);

#define REPLY_TEXT 0xFFFFU

/* REPLCODE.C, JOINLINE.C, CLIENTXT.C, TRIMLINE.C: text for client programs */
extern void put_reply_code(int code);
extern void join_lines(char *text);
extern void client_text(char *text);
extern void trim_lines(char *text);

/* RANDOM.C: random numbers */
extern int rndint(int low,int high);
extern long rndlong(long low,long high);
extern long rndnext(long limit);

/* ROTATE.C: rotate the bits of a number */
extern unsigned long rotr32(unsigned long value,int count);
extern unsigned long rotl32(unsigned long value,int count);
extern unsigned rotr16(unsigned value,int count);
extern unsigned rotl16(unsigned value,int count);
extern unsigned char rotr8(unsigned char value,int count);
extern unsigned char rotl8(unsigned char value,int count);

/* SHA.C: the digest that a registration key is made of */
extern unsigned long sha_first_word(int length,char *text);
extern void sha_init(struct digest *d);
extern void sha_update(struct digest *d,int length,char *text);
extern void sha_transform(struct digest *d);
extern void sha_final(struct digest *d);
extern void sha_swap_words(unsigned long *data,int length);

#endif
#endif
