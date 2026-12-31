/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_rand.h
 * \brief random number generator.
 *
 * This implementation of Mersenne twister proposed by
 * M. Matsumoto and T. Nishimura (1995) is a simple
 * rearrangement of the code written by Mr. Isaku Wada.
 * The original sources zmtrand.{h,c} are available at:
 *  http://www001.upp.so-net.ne.jp/isaku/index.html
 * \author Zhidao
 */

#include <zeda/zeda_misc.h>

#ifndef __ZEDA_RAND_H__
#define __ZEDA_RAND_H__

/*! random number operations are not available in the kernel space */
#ifndef __KERNEL__

/* ********************************************************** */
/*! \defgroup rand default random number generator
 * convenient reimplementations of the standard rand() function.
 * Note that they are naive implementations of pseudo-random
 * byte sequences.
 * \{ *//* ************************************************** */

/*! \cond */
#define Z_RAND_MT_HISTORY 623
/*! \endcond */

/*! \struct zRandMT
 * \brief random number generator based on Mersenne twister.
 */
ZDEF_STRUCT( __ZEDA_CLASS_EXPORT, zRandMT ){
  ulong  x[Z_RAND_MT_HISTORY+1]; /*!< state vector */
  int    index;                  /*!< index */
  bool   nd_sw;                  /*!< a switch for normal distribution */
  double nd_last;                /*!< a memory for normal distribution */
};

__BEGIN_DECLS

/*! \brief initialize a random number generator based on Mersenne twister.
 *
 * zRandInitMT() initializes Mersenne twister \a mt by seeding the current
 * time for a new history.
 *
 * zRandInitSeedMT() initializes \a mt by explicitly seeding a number
 * \a seed.
 *
 * For both functions, if the null pointer is given for \a mt, the internal
 * default generator instance is used.
 * \return
 * zRandInitMT() and zRandInitSeedMT() return the seed value provided to
 * the generator.
 */
__ZEDA_EXPORT ulong zRandInitMT(zRandMT *mt);
__ZEDA_EXPORT ulong zRandInitSeedMT(zRandMT *mt, ulong seed);

/*! \brief a pseudo-random integer between \a min and \a max. */
__ZEDA_EXPORT int zRandMTI(zRandMT *mt, int min, int max);

/*! \brief a pseudo-random double-precision floating-point value
 * between \a min and \a max. */
__ZEDA_EXPORT double zRandMTF(zRandMT *mt, double min, double max);

/*! \brief a pseudo-random double-precision floating-point value
 * in the range of [0,1]. */
__ZEDA_EXPORT double zRandMTN(zRandMT *mt);

/*! \brief a pseudo-random value in the range of [0,1). */
__ZEDA_EXPORT double zRandMTNU(zRandMT *mt);

/*! \brief return a pointer to the default random number generator.
 *
 * If the default generator has not been initialized yet, it is initialized
 * by seeding the current time.
 */
__ZEDA_EXPORT zRandMT *zRandMTDefault(void);

#define zRandInitSeed( s )  zRandInitSeedMT( NULL, (s) )
#define zRandInit()         zRandInitMT( NULL )
#define zRandI(min,max)     zRandMTI( NULL, min, max )
#define zRandF(min,max)     zRandMTF( NULL, min, max )
#define zRandN()            zRandMTN( NULL )
#define zRandNU()           zRandMTNU( NULL )

__END_DECLS

/*! \} */

#endif /* __KERNEL__ */

#endif /* __ZEDA_RAND_H__ */
