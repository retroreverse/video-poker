/***************************************************************************
 *                                                                         *
 *   SHA.C                                                              *
 *                                                                         *
 *   The digest a registration key is made from: SHA-1 as first            *
 *   published (SHA-0, without the rotation in the message schedule),      *
 *   of which only the first word is used.                                 *
 *                                                                         *
 **************************************************************************/

#include "HOST.H"
#ifndef GCWINNT
#undef setmem                 /* the routine itself, not the SDK's memset() */
#endif
#include "SFALIB.H"

/* the hash a digest starts from */
static unsigned long sha_seed[5] = {0x67452301L, 0xEFCDAB89L, 0x98BADCFEL,
                                    0x10325476L, 0xC3D2E1F0L};

/*
First word of the digest of a text.
*/
#ifdef GCWINNT
unsigned long sha_first_word(             /* first word of a digest    */
                             short length, /*   length of the text      */
                             char* input) /*   the text                */
#else
unsigned long sha_first_word(             /* first word of a digest    */
                             int length,  /*   length of the text      */
                             char* input) /*   the text                */
#endif
{
  struct digest ctx;

  sha_init(&ctx);
  sha_update(&ctx, length, input);
  sha_final(&ctx);
  return (ctx.h[0]);
}

/*
Starts a digest.
*/
void sha_init(struct digest* ctx) /* start a digest                  */
{
#ifdef GCWINNT
  short i;
#else
  int i;
#endif

  for (i = 0; i < 5; i++) {
    ctx->h[i] = sha_seed[i];
  }
  ctx->count[0] = 0;
  ctx->count[1] = 0;
}

/*
Adds count bytes to a digest.  Whole blocks of 64 bytes are hashed at once;
what is left waits in the block.  (sic) A second call would write over it.
*/
#ifdef GCWINNT
void sha_update(                      /* add text to a digest          */
                struct digest* ctx, /*   the digest                  */
                short count,          /*   number of bytes             */
                char* input)          /*   the bytes                   */
#else
void sha_update(                      /* add text to a digest          */
                struct digest* ctx, /*   the digest                  */
                int count,            /*   number of bytes             */
                char* input)          /*   the bytes                   */
#endif
{
  /* the length is counted in bits, in two words */
  if (ctx->count[0] + ((long)count << 3) < ctx->count[0]) {
    ctx->count[1]++;
  }
  ctx->count[0] += (long)count << 3;
  ctx->count[1] += (long)count >> 29;
  while (count >= 64) {
    memcpy(ctx->block, input, 64);
    sha_swap_words(ctx->block, 64);
    sha_transform(ctx);
    input += 64;
    count -= 64;
  }
  memcpy(ctx->block, input, count);
}

/*
Hashes one block of 64 bytes: 80 rounds in four groups of 20.
*/
void sha_transform(struct digest* ctx) /* hash one block             */
{
#ifdef GCWINNT
  short i;
#else
  int i;
#endif
  unsigned long temp, a, b, c, d, e, w[80];

  /* the 16 words of the block are spread out to 80 */
  for (i = 0; i < 16; ++i) {
    w[i] = ctx->block[i];
  }
  for (i = 16; i < 80; ++i) {
    w[i] = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
  }
  a = ctx->h[0];
  b = ctx->h[1];
  c = ctx->h[2];
  d = ctx->h[3];
  e = ctx->h[4];
  for (i = 0; i < 80; ++i) {
    if (i < 20) {
      temp = ((a << 5) | (a >> 27)) + ((b & c) | (~b & d)) + e + w[i] +
             0x5A827999L;
    } else if (i < 40) {
      temp = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0x6ED9EBA1L;
    } else if (i < 60) {
      temp = ((a << 5) | (a >> 27)) + ((b & c) | (b & d) | (c & d)) + e +
             w[i] + 0x8F1BBCDCL;
    } else {
      temp = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0xCA62C1D6L;
    }
    e = d;
    d = c;
    c = (b << 30) | (b >> 2);
    b = a;
    a = temp;
  }
  ctx->h[0] += a;
  ctx->h[1] += b;
  ctx->h[2] += c;
  ctx->h[3] += d;
  ctx->h[4] += e;
}

/*
Ends a digest: the end mark 0x80, zeros up to the last 8 bytes, the length
in bits, and the last block is hashed.
*/
void sha_final(struct digest* ctx) /* end a digest                   */
{
  unsigned long low, high;
#ifdef GCWINNT
  short count;
#else
  int count;
#endif

  low = ctx->count[0];
  high = ctx->count[1];
#ifdef GCWINNT
  count = (short)((ctx->count[0] >> 3) & 0x3F);
#else
  count = (int)((ctx->count[0] >> 3) & 0x3F);
#endif
  ((unsigned char*)ctx->block)[count++] = 0x80;
  if (count > 56) {
    /* no room for the length: it goes into a block of its own */
    setmem((char*)ctx->block + count, 64 - count, 0);
    sha_swap_words(ctx->block, 64);
    sha_transform(ctx);
    setmem(ctx->block, 56, 0);
  } else {
    setmem((char*)ctx->block + count, 56 - count, 0);
  }
  sha_swap_words(ctx->block, 64);
  ctx->block[14] = high;
  ctx->block[15] = low;
  sha_transform(ctx);
  /* (sic) the block, not the hash, is swapped back */
  sha_swap_words(ctx->block, 20);
}

/*
Reverses the byte order of every long in a buffer.
*/
#ifdef GCWINNT
void sha_swap_words(                     /* reverse the bytes of longs */
                    unsigned long* data, /*   the longs                */
                    short length)        /*   length in bytes          */
#else
void sha_swap_words(                     /* reverse the bytes of longs */
                    unsigned long* data, /*   the longs                */
                    int length)          /*   length in bytes          */
#endif
{
#ifdef GCWINNT
  short i;
#else
  int i;
#endif
  unsigned long t;

  length = (unsigned)length >> 2;
  for (i = 0; i < length; ++i) {
    t = (data[i] << 16) | (data[i] >> 16);
    data[i] = ((t & 0xFF00FF00L) >> 8) | ((t & 0x00FF00FFL) << 8);
  }
}
