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

/* ********************************************************** */
/* array of an arbitrary rank
 * ********************************************************** */

/* (Arrays of different types of elements defined by ZEDA_DEF_ARRAY_N_CLASS() are manipulated through
 * the common structure _zArrayN, whose members are laid in the same order. The pointer to the buffer is
 * accessed as void *, and the size of an element is given separately.) */

/* address of an element at an offset in a buffer. */
#define _zArrayNBufOffset(buf,offset,elemsize) ( (void *)( (byte *)(buf) + (size_t)(offset) * (elemsize) ) )

/* set strides of a contiguous array from capacities. */
static void _zArrayNSetStride(int rank, const int capacity[], int stride[])
{
  int i, s = 1;

  for( i=rank-1; i>=0; i-- ){
    stride[i] = s;
    s *= capacity[i];
  }
}

/* product of integers. */
static int _zArrayNProd(int n, const int val[])
{
  int i, p = 1;

  for( i=0; i<n; i++ ) p *= val[i];
  return p;
}

/* check if a rank and sizes are valid, and the number of elements does not overflow. */
static bool _zArrayNSizeIsValid(int rank, const int size[], size_t elemsize)
{
  int i;
  size_t n = 1;

  if( rank < 0 ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_INVALID_RANK, rank );
    return false;
  }
  for( i=0; i<rank; i++ ){
    if( size[i] < 0 ){
      ZRUNERROR( ZEDA_ERR_ARRAYN_INVALID_SIZE, size[i], i );
      return false;
    }
    if( size[i] > 0 && n > (size_t)INT_MAX / size[i] ){
      ZRUNERROR( ZEDA_ERR_ARRAYN_TOOLARGE );
      return false;
    }
    n *= size[i];
  }
  if( elemsize > 0 && n > ( (size_t)-1 ) / elemsize ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_TOOLARGE );
    return false;
  }
  return true;
}

/* allocate the sizes, the capacities and the strides of an array. */
static int *_zArrayNAllocDim(int rank)
{
  int *dim;

  if( rank == 0 ) return NULL;
  if( !( dim = zAlloc( int, rank*3 ) ) ) ZALLOCERROR();
  return dim;
}

/* set the sizes, the capacities and the strides of an array. */
static void _zArrayNSetDim(_zArrayN *array, int rank, int *dim)
{
  array->rank = rank;
  array->size = dim;
  array->capacity = dim ? dim + rank : NULL;
  array->stride = dim ? dim + rank*2 : NULL;
}

/* free an array of an arbitrary rank. */
void _zArrayNFree(_zArrayN *array)
{
  zFree( array->size );
  if( zArrayNIsAllocated(array) ) zFree( array->buf );
  zArrayNInit( array );
}

/* allocate the sizes, the capacities and the strides, and the buffer of an array. */
static bool _zArrayNAllocDimBuf(int rank, const int size[], const int capacity[], size_t elemsize, int **dim, void **buf)
{
  int i, n;

  *dim = NULL;
  *buf = NULL;
  if( !_zArrayNSizeIsValid( rank, size, elemsize ) ) return false;
  if( rank == 0 ){
    if( !( *buf = zAlloc( byte, elemsize ) ) ){
      ZALLOCERROR();
      return false;
    }
    return true;
  }
  if( !( *dim = _zArrayNAllocDim( rank ) ) ) return false;
  for( i=0; i<rank; i++ ){
    (*dim)[i] = size[i];
    (*dim)[rank+i] = capacity && capacity[i] > size[i] ? capacity[i] : size[i];
  }
  if( !_zArrayNSizeIsValid( rank, *dim + rank, elemsize ) ){
    zFree( *dim );
    return false;
  }
  if( ( n = _zArrayNProd( rank, *dim + rank ) ) > 0 && !( *buf = zAlloc( byte, (size_t)n*elemsize ) ) ){
    ZALLOCERROR();
    zFree( *dim );
    return false;
  }
  return true;
}

/* allocate an array of an arbitrary rank with capacities. */
bool _zArrayNAllocCapacity(_zArrayN *array, size_t elemsize, int rank, const int size[], const int capacity[])
{
  int *dim;
  void *buf;

  if( !_zArrayNAllocDimBuf( rank, size, capacity, elemsize, &dim, &buf ) ){
    _zArrayNFree( array );
    return false;
  }
  /* the previous contents are freed after allocation, since size and capacity may be those of array itself. */
  _zArrayNFree( array );
  _zArrayNSetDim( array, rank, dim );
  _zArrayNSetStride( rank, array->capacity, array->stride );
  array->buf = buf;
  array->mode = ZEDA_ARRAY_ALLOCATED;
  return true;
}

/* allocate an array of an arbitrary rank of sizes given by variable arguments. */
bool zArrayNAllocList(void *array, size_t elemsize, int rank, ...)
{
  int *size, i;
  va_list args;
  bool ret;

  if( rank < 0 ){
    _zArrayNFree( (_zArrayN *)array );
    ZRUNERROR( ZEDA_ERR_ARRAYN_INVALID_RANK, rank );
    return false;
  }
  if( rank == 0 ) return _zArrayNAllocCapacity( (_zArrayN *)array, elemsize, 0, NULL, NULL );
  if( !( size = zAlloc( int, rank ) ) ){
    _zArrayNFree( (_zArrayN *)array );
    ZALLOCERROR();
    return false;
  }
  va_start( args, rank );
  for( i=0; i<rank; i++ ) size[i] = va_arg( args, int );
  va_end( args );
  ret = _zArrayNAllocCapacity( (_zArrayN *)array, elemsize, rank, size, NULL );
  zFree( size );
  return ret;
}

/* move an array of an arbitrary rank to another. */
void _zArrayNMoveTo(_zArrayN *src, _zArrayN *dest)
{
  if( src == dest ) return;
  _zArrayNFree( dest );
  *dest = *src;
  zArrayNInit( src );
}

/* clone an array of an arbitrary rank. */
bool _zArrayNClone(const _zArrayN *src, _zArrayN *dest, size_t elemsize)
{
  if( src == dest ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_SAME );
    return false;
  }
  if( src->mode == ZEDA_ARRAY_NONE ){
    _zArrayNFree( dest );
    return true;
  }
  if( !_zArrayNAllocCapacity( dest, elemsize, src->rank, src->size, zArrayNIsAllocated(src) ? src->capacity : NULL ) )
    return false;
  _zArrayNCopyNC( src, dest, elemsize );
  return true;
}

/* make an array of an arbitrary rank borrow a buffer. */
bool _zArrayNAssign(_zArrayN *array, int rank, const int size[], const int stride[], void *buf)
{
  int *dim, i;

  if( !_zArrayNSizeIsValid( rank, size, 0 ) ){
    _zArrayNFree( array );
    return false;
  }
  if( !( dim = _zArrayNAllocDim( rank ) ) && rank > 0 ){
    _zArrayNFree( array );
    return false;
  }
  _zArrayNFree( array ); /* freed after allocation, since size and stride may be those of array itself */
  _zArrayNSetDim( array, rank, dim );
  for( i=0; i<rank; i++ ){
    array->size[i] = array->capacity[i] = size[i];
    if( stride ) array->stride[i] = stride[i];
  }
  if( !stride ) _zArrayNSetStride( rank, array->size, array->stride );
  array->buf = buf;
  array->mode = ZEDA_ARRAY_BORROWED;
  return true;
}

/* check if an axis of an array of an arbitrary rank is valid. */
bool _zArrayNAxisIsValid(const _zArrayN *array, int axis)
{
  if( axis < 0 || axis >= array->rank ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_INVALID_AXIS, axis, array->rank );
    return false;
  }
  return true;
}

/* check if a range along an axis of an array of an arbitrary rank is valid. */
bool _zArrayNRangeIsValid(const _zArrayN *array, int axis, int start, int len)
{
  if( !_zArrayNAxisIsValid( array, axis ) ) return false;
  if( start < 0 || len < 0 || start > array->size[axis] - len ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_INVALID_RANGE, start, start+len, axis, array->size[axis] );
    return false;
  }
  return true;
}

/* make an array of an arbitrary rank borrow a part of another. */
bool _zArrayNSlice(const _zArrayN *src, int axis, int start, int len, bool select, _zArrayN *view, size_t elemsize)
{
  int *dim, rank, i, j;

  if( src == view ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_SAME );
    return false;
  }
  if( !_zArrayNRangeIsValid( src, axis, start, len ) ){
    _zArrayNFree( view );
    return false;
  }
  rank = select ? src->rank - 1 : src->rank;
  if( !( dim = _zArrayNAllocDim( rank ) ) && rank > 0 ){
    _zArrayNFree( view );
    return false;
  }
  _zArrayNFree( view );
  _zArrayNSetDim( view, rank, dim );
  for( j=0, i=0; i<src->rank; i++ ){
    if( select && i == axis ) continue;
    view->size[j] = view->capacity[j] = i == axis ? len : src->size[i];
    view->stride[j++] = src->stride[i];
  }
  view->buf = _zArrayNBufOffset( src->buf, start * src->stride[axis], elemsize );
  view->mode = ZEDA_ARRAY_BORROWED;
  return true;
}

/* number of elements of an array of an arbitrary rank. */
int _zArrayNElemNum(const _zArrayN *array)
{
  return array->mode == ZEDA_ARRAY_NONE ? 0 : _zArrayNProd( array->rank, array->size );
}

/* check if an array of an arbitrary rank has given sizes. */
bool _zArrayNSizeIs(const _zArrayN *array, int rank, const int size[])
{
  int i;

  if( array->rank != rank ) return false;
  for( i=0; i<rank; i++ )
    if( array->size[i] != size[i] ) return false;
  return true;
}

/* check if two arrays of an arbitrary rank have the same sizes. */
bool _zArrayNSizeIsEqual(const _zArrayN *array1, const _zArrayN *array2)
{
  if( ( array1->mode == ZEDA_ARRAY_NONE ) != ( array2->mode == ZEDA_ARRAY_NONE ) ) return false;
  return _zArrayNSizeIs( array1, array2->rank, array2->size );
}

/* offset of an element of an array of an arbitrary rank. */
int _zArrayNOffset(const _zArrayN *array, const int idx[])
{
  int i, offset = 0;

  for( i=0; i<array->rank; i++ ) offset += idx[i] * array->stride[i];
  return offset;
}

/* check if an index of an element of an array of an arbitrary rank is valid. */
bool _zArrayNIdxIsValid(const _zArrayN *array, const int idx[])
{
  int i;

  if( array->mode == ZEDA_ARRAY_NONE ) return false;
  for( i=0; i<array->rank; i++ )
    if( idx[i] < 0 || idx[i] >= array->size[i] ) return false;
  return true;
}

/* number of rows of an array of an arbitrary rank. */
int _zArrayNRowNum(const _zArrayN *array)
{
  if( array->mode == ZEDA_ARRAY_NONE ) return 0;
  return array->rank > 0 ? _zArrayNProd( array->rank-1, array->size ) : 1;
}

/* the first of the last axes of an array of an arbitrary rank along which elements are laid with a uniform stride. */
int _zArrayNUniformAxis(const _zArrayN *array)
{
  int a;

  for( a=array->rank-1; a>0; a-- )
    if( array->stride[a-1] != array->size[a] * array->stride[a] ) break;
  return a > 0 ? a : 0;
}

/* rows of an array of an arbitrary rank, each of which consists of axes at and after an axis. */
zArrayNRows *_zArrayNRowsInit(zArrayNRows *rows, const _zArrayN *array, int axis)
{
  rows->axis = axis;
  if( array->mode == ZEDA_ARRAY_NONE ){
    rows->num = rows->len = 0;
  } else{
    rows->num = _zArrayNProd( axis, array->size );
    rows->len = _zArrayNProd( array->rank - axis, array->size + axis );
  }
  return rows;
}

/* offset of the i-th sub-array consisting of the axes at and after an axis. */
/* (the index is decomposed into indices of the outer axes by division, so that no work array is needed.) */
int _zArrayNOuterOffset(const _zArrayN *array, int axis, int i)
{
  int a, offset = 0;

  for( a=axis-1; a>=0; a-- ){
    offset += ( i % array->size[a] ) * array->stride[a];
    i /= array->size[a];
  }
  return offset;
}

/* copy an array of an arbitrary rank to another without checking the sizes. */
void _zArrayNCopyNC(const _zArrayN *src, _zArrayN *dest, size_t elemsize)
{
  zArrayNRows rows;
  int i, j, ss, sd;
  byte *ps, *pd;

  zArrayNRows2( &rows, src, dest );
  ss = zArrayNRowStride( src ) * elemsize;
  sd = zArrayNRowStride( dest ) * elemsize;
  for( i=0; i<rows.num; i++ ){
    ps = (byte *)_zArrayNBufOffset( src->buf, _zArrayNOuterOffset( src, rows.axis, i ), elemsize );
    pd = (byte *)_zArrayNBufOffset( dest->buf, _zArrayNOuterOffset( dest, rows.axis, i ), elemsize );
    if( ss == (int)elemsize && sd == (int)elemsize )
      memmove( pd, ps, elemsize*rows.len );
    else
      for( j=0; j<rows.len; j++, ps+=ss, pd+=sd ) memmove( pd, ps, elemsize );
  }
}

/* copy an array of an arbitrary rank to another. */
bool _zArrayNCopy(const _zArrayN *src, _zArrayN *dest, size_t elemsize)
{
  if( !_zArrayNSizeIsEqual( src, dest ) ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_SIZE_MISMATCH );
    return false;
  }
  _zArrayNCopyNC( src, dest, elemsize );
  return true;
}

/* check if the size of an array of an arbitrary rank can be changed. */
static bool _zArrayNIsResizable(const _zArrayN *array)
{
  if( zArrayNIsBorrowed(array) ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_BORROWED );
    return false;
  }
  return true;
}

/* insert sub-arrays along an axis of an array of an arbitrary rank. */
bool _zArrayNInsert(_zArrayN *array, int axis, int pos, int n, const void *val, size_t elemsize)
{
  int i, nouter, s;
  byte *base, *p, *pe;

  if( !_zArrayNIsResizable( array ) || !_zArrayNAxisIsValid( array, axis ) ) return false;
  if( pos < 0 || n < 0 || pos > array->size[axis] ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_INVALID_RANGE, pos, pos+n, axis, array->size[axis] );
    return false;
  }
  if( n > array->capacity[axis] - array->size[axis] ){
    ZRUNERROR( ZEDA_ERR_ARRAYN_CAPACITY, array->capacity[axis], axis, array->size[axis] + n );
    return false;
  }
  if( n == 0 ) return true;
  nouter = _zArrayNProd( axis, array->size );
  s = array->stride[axis];
  for( i=0; i<nouter; i++ ){
    base = (byte *)_zArrayNBufOffset( array->buf, _zArrayNOuterOffset( array, axis, i ), elemsize );
    memmove( base + (size_t)(pos+n)*s*elemsize, base + (size_t)pos*s*elemsize,
      elemsize * ( array->size[axis] - pos ) * s );
    for( p=base+(size_t)pos*s*elemsize, pe=p+(size_t)n*s*elemsize; p<pe; p+=elemsize )
      memcpy( p, val, elemsize );
  }
  array->size[axis] += n;
  return true;
}

/* delete sub-arrays along an axis of an array of an arbitrary rank. */
bool _zArrayNDelete(_zArrayN *array, int axis, int pos, int n, size_t elemsize)
{
  int i, nouter, s;
  byte *base;

  if( !_zArrayNIsResizable( array ) || !_zArrayNRangeIsValid( array, axis, pos, n ) ) return false;
  if( n == 0 ) return true;
  nouter = _zArrayNProd( axis, array->size );
  s = array->stride[axis];
  for( i=0; i<nouter; i++ ){
    base = (byte *)_zArrayNBufOffset( array->buf, _zArrayNOuterOffset( array, axis, i ), elemsize );
    memmove( base + (size_t)pos*s*elemsize, base + (size_t)(pos+n)*s*elemsize,
      elemsize * ( array->size[axis] - pos - n ) * s );
  }
  array->size[axis] -= n;
  return true;
}

/* reallocate the buffer of an array of an arbitrary rank with new capacities. */
static bool _zArrayNRealloc(_zArrayN *array, const int capacity[], size_t elemsize)
{
  _zArrayN tmp;
  int *stride, i, n;
  void *buf = NULL;

  if( !_zArrayNSizeIsValid( array->rank, capacity, elemsize ) ) return false;
  if( !( stride = zAlloc( int, array->rank ) ) ){
    ZALLOCERROR();
    return false;
  }
  _zArrayNSetStride( array->rank, capacity, stride );
  if( ( n = _zArrayNProd( array->rank, capacity ) ) > 0 && !( buf = zAlloc( byte, (size_t)n*elemsize ) ) ){
    ZALLOCERROR();
    zFree( stride );
    return false;
  }
  if( _zArrayNElemNum( array ) > 0 ){
    tmp.mode = ZEDA_ARRAY_BORROWED;
    tmp.rank = array->rank;
    tmp.size = tmp.capacity = array->size;
    tmp.stride = stride;
    tmp.buf = buf;
    _zArrayNCopyNC( array, &tmp, elemsize );
  }
  for( i=0; i<array->rank; i++ ){
    array->capacity[i] = capacity[i];
    array->stride[i] = stride[i];
  }
  zFree( array->buf );
  array->buf = buf;
  zFree( stride );
  return true;
}

/* increase the capacity of an axis of an array of an arbitrary rank. */
bool _zArrayNReserve(_zArrayN *array, int axis, int capacity, size_t elemsize)
{
  int *cap, i;
  bool ret;

  if( !_zArrayNIsResizable( array ) || !_zArrayNAxisIsValid( array, axis ) ) return false;
  if( capacity <= array->capacity[axis] ) return true;
  if( !( cap = zAlloc( int, array->rank ) ) ){
    ZALLOCERROR();
    return false;
  }
  for( i=0; i<array->rank; i++ ) cap[i] = array->capacity[i];
  cap[axis] = capacity;
  ret = _zArrayNRealloc( array, cap, elemsize );
  zFree( cap );
  return ret;
}

/* decrease the capacities of an array of an arbitrary rank to the sizes. */
bool _zArrayNShrink(_zArrayN *array, size_t elemsize)
{
  int i;

  if( !_zArrayNIsResizable( array ) ) return false;
  for( i=0; i<array->rank; i++ )
    if( array->capacity[i] != array->size[i] ) break;
  if( i == array->rank ) return true;
  return _zArrayNRealloc( array, array->size, elemsize );
}
