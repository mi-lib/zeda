/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 *
 * zeda_array - array operation.
 */

#include <zeda/zeda_array.h>

/* partition an array of pointers based on a pivot. */
int zQuickPartition(void *array, int nmemb, int size, int (* cmp)(void*,void*,void*), void *priv, int pivot_id)
{
  byte *base, *pivot;
  int i, t, h, m;

  base = (byte *)array;
  for( t=0, h=nmemb-1, m=pivot_id; ; t++, h-- ){
    pivot = base + size*m;
    while( cmp( pivot, base+size*t, priv ) > 0 ) t++;
    while( cmp( pivot, base+size*h, priv ) < 0 ) h--;
    if( t >= h ) break; /* no need to swap any elements in this try */
    for( i=0; i<size; i++ )
      zSwap( byte, base[size*t+i], base[size*h+i] );
    /* keep track of the pivot element */
    if( m == t ) m = h;
    else
    if( m == h ) m = t;
  }
  return t == h ? t + 1 : t;
}

/* the minimum number of elements of an array to choose a pivot by Tukey's ninther. */
#define ZEDA_QUICKSORT_NINTHER_MIN 40

/* index of the median of three elements of an array. */
static int _zQuickMedian3(byte *base, int size, int i, int j, int k, int (* cmp)(void*,void*,void*), void *priv)
{
  if( cmp( base+size*i, base+size*j, priv ) < 0 ){
    if( cmp( base+size*j, base+size*k, priv ) < 0 ) return j;
    return cmp( base+size*i, base+size*k, priv ) < 0 ? k : i;
  }
  if( cmp( base+size*j, base+size*k, priv ) > 0 ) return j;
  return cmp( base+size*i, base+size*k, priv ) > 0 ? k : i;
}

/* choose a pivot of an array by the median of the head, the middle and the tail for a small array,
 * or by Tukey's ninther (the median of the medians of three triplets) for a large array, so that
 * partially sorted arrays (e.g. ascending/descending, V-shaped and organ-pipe arrays) are not split
 * unevenly. See J. L. Bentley and M. D. McIlroy, Engineering a Sort Function, Software--Practice and
 * Experience, 23(11), pp. 1249-1265, 1993.
 * Since the pivot is not the unique maximum of the array, zQuickPartition() never returns nmemb. */
static int _zQuickPivot(void *array, int nmemb, int size, int (* cmp)(void*,void*,void*), void *priv)
{
  byte *base;
  int m, s;

  m = ( nmemb - 1 ) / 2;
  if( nmemb < 3 ) return m;
  base = (byte *)array;
  if( nmemb < ZEDA_QUICKSORT_NINTHER_MIN )
    return _zQuickMedian3( base, size, 0, m, nmemb-1, cmp, priv );
  s = nmemb / 8;
  return _zQuickMedian3( base, size,
    _zQuickMedian3( base, size, 0, s, 2*s, cmp, priv ),
    _zQuickMedian3( base, size, m-s, m, m+s, cmp, priv ),
    _zQuickMedian3( base, size, nmemb-1-2*s, nmemb-1-s, nmemb-1, cmp, priv ), cmp, priv );
}

/* quick sort for an array. */
void zQuickSort(void *array, int nmemb, int size, int (* cmp)(void*,void*,void*), void *priv)
{
  int t;

  while( nmemb > 1 ){
    t = zQuickPartition( array, nmemb, size, cmp, priv, _zQuickPivot( array, nmemb, size, cmp, priv ) );
    /* recurse into the smaller partition and iterate on the larger, so that the depth of recursion is O(log nmemb). */
    if( t < nmemb - t ){
      zQuickSort( array, t, size, cmp, priv );
      array = (byte *)array + size*t;
      nmemb -= t;
    } else{
      zQuickSort( (byte *)array + size*t, nmemb - t, size, cmp, priv );
      nmemb = t;
    }
  }
}

/* insert a member into an array at sorted position. */
void *zInsertSort(void *array, void *memb, int i, int nmemb, int size, int (* cmp)(void*,void*,void*), void *priv)
{
  byte *p;

  if( i >= nmemb ){
    ZRUNERROR( ZEDA_ERR_INSERTIONSORT_OCCUPIED );
    return NULL;
  }
  for( p=(byte*)array+size*i; p > (byte*)array && cmp( p-size, memb, priv ) > 0; p-=size ){
    memcpy( p, p-size, size );
  }
  return memcpy( p, memb, size );
}

/* select an element of an array. */
static void *_zQuickSelect(void *array, int nmemb, int size, int order, int (* cmp)(void*,void*,void*), void *priv)
{
  int pid;

  while( nmemb > 1 ){
    pid = zQuickPartition( array, nmemb, size, cmp, priv, _zQuickPivot( array, nmemb, size, cmp, priv ) );
    if( order < pid ){
      nmemb = pid;
    } else{
      array = (byte *)array + size*pid;
      nmemb -= pid;
      order -= pid;
    }
  }
  return array;
}

/* select an element of an array. */
void *zQuickSelect(void *array, int nmemb, int size, int order, int (* cmp)(void*,void*,void*), void *priv)
{
  if( !cmp ){
    ZRUNERROR( ZEDA_ERR_QUICKSORT_NO_COMPARATOR );
    return NULL;
  }
  if( nmemb <= 0 ){
    ZRUNERROR( ZEDA_ERR_QUICKSELECT_EMPTY );
    return NULL;
  }
  if( order < 0 || order >= nmemb ){
    ZRUNERROR( ZEDA_ERR_QUICKSELECT_INVALID_ORDER, order, nmemb - 1 );
    return NULL;
  }
  return _zQuickSelect( array, nmemb, size, order, cmp, priv );
}

/* select the median of an array. */
void *zQuickMedian(void *array, int nmemb, int size, int (* cmp)(void*,void*,void*), void *priv)
{
  return zQuickSelect( array, nmemb, size, nmemb / 2, cmp, priv );
}
