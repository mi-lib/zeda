#include <zeda/zeda.h>

ZEDA_DEF_ARRAY_CLASS( int_array_t, int );

typedef struct{ char dummy[0x100000]; } large_t;
ZEDA_DEF_ARRAY_CLASS( large_array_t, large_t );

void assert_array_elemsize(void)
{
  int_array_t array;
  bool result1, result2;

  zArrayAlloc( &array, int, 0 );
  result1 = zArrayElemSize(&array) == 0;
  zArrayAlloc( &array, int, 1 );
  result2 = zArrayElemSize(&array) == sizeof(int);
  zArrayFree( &array );
  zAssert( zArrayElemSize (invalid case), result1 );
  zAssert( zArrayElemSize (valid case), result2 );
}

void assert_array_resize(void)
{
  int_array_t array;
  const int size = 5;
  int n;
  bool result1, result2, result3, result4, result5, result6;

  zArrayAlloc( &array, int, size );
  zArrayResize( &array, -1 );
  result1 = zArraySize(&array) == zArrayCapacity(&array);
  zArrayResize( &array, 0 );
  result2 = zArraySize(&array) == 0;
  zArrayResize( &array, size );
  result3 = zArraySize(&array) == size;
  zArrayResize( &array, size*2 );
  result4 = zArraySize(&array) == size;
  n = 2;
  zArrayResize( &array, n++ );
  result5 = zArraySize(&array) == 2 && n == 3;
  n = size*2;
  zArrayResize( &array, n++ );
  result6 = zArraySize(&array) == 2 && n == size*2+1;
  zArrayFree( &array );
  zAssert( zArrayResize (negative case), result1 );
  zAssert( zArrayResize (zero case), result2 );
  zAssert( zArrayResize (up-to-capacity case), result3 );
  zAssert( zArrayResize (exceeded case), result4 );
  zAssert( zArrayResize (single evaluation of size), result5 );
  zAssert( zArrayResize (single evaluation of size in exceeded case), result6 );
}

void assert_array_pos_is_valid(void)
{
  int_array_t array;
  int size = 5;
  bool result1, result2, result3, result4;

  zArrayAlloc( &array, int, size );
  size--;
  zArrayResize( &array, size );
  result1 = !zArrayPosIsValid( &array, -1 );
  result2 = zArrayPosIsValid( &array, 0 );
  result3 = zArrayPosIsValid( &array, size-1 );
  result4 = !zArrayPosIsValid( &array, size );
  zArrayFree( &array );
  zAssert( zArrayPosIsValid (negative case), result1 );
  zAssert( zArrayPosIsValid (zero case), result2 );
  zAssert( zArrayPosIsValid (maximum case), result3 );
  zAssert( zArrayPosIsValid (exceeded case), result4 );
}

void assert_array_move(void)
{
  int_array_t array_src, array_dest;
  const int size = 5;
  bool result;

  zArrayAlloc( &array_src, int, size );
  zArrayInit( &array_dest );
  zArrayMoveTo( &array_src, &array_dest );
  result = zArraySize(&array_src) == 0 && zArraySize(&array_dest) == size;
  zArrayFree( &array_src );
  zArrayFree( &array_dest );
  zAssert( zArrayMoveTo, result );
}

void assert_array_add(void)
{
  int_array_t array;
  int val;
  bool result1, result2;

  zArrayAlloc( &array, int, 5 );
  zArrayResize( &array, 0 );
  val = 1; zArrayAdd( &array, int, &val );
  val = 2; zArrayAdd( &array, int, &val );
  val = 3; zArrayAdd( &array, int, &val );
  result1 = zArraySize(&array) == 3 && zArrayCapacity(&array) == 5;
  val = 4; zArrayAdd( &array, int, &val );
  val = 5; zArrayAdd( &array, int, &val );
  val = 6; zArrayAdd( &array, int, &val );
  result2 = zArraySize(&array) == 6 && zArrayCapacity(&array) == 6;
  zArrayFree( &array );
  zAssert( zArrayAdd (up-to-capacity case), result1 );
  zAssert( zArrayAdd (over-capacity case), result2 );
}

void assert_array_expand(void)
{
  int_array_t array;
  large_array_t large_array;
  int i, n, *buf;
  bool result1, result2, result3, result4, result5, result6, result7, result8, result9, result10;

  zArrayInit( &array );
  zArrayExpand( &array, int, 1 );
  result1 = zArraySize(&array) == 1 && zArrayCapacity(&array) == ZEDA_ARRAY_CHUNK_MIN;
  *zArrayHead(&array) = 0;
  for( i=1; i<ZEDA_ARRAY_CHUNK_MIN; i++ ){
    zArrayExpand( &array, int, zArraySize(&array)+1 );
    *zArrayHead(&array) = i;
  }
  result2 = zArraySize(&array) == ZEDA_ARRAY_CHUNK_MIN && zArrayCapacity(&array) == ZEDA_ARRAY_CHUNK_MIN;
  zArrayExpand( &array, int, ZEDA_ARRAY_CHUNK_MIN+1 );
  *zArrayHead(&array) = ZEDA_ARRAY_CHUNK_MIN;
  result3 = zArraySize(&array) == ZEDA_ARRAY_CHUNK_MIN+1 && zArrayCapacity(&array) == ZEDA_ARRAY_CHUNK_MIN*2;
  zArrayExpand( &array, int, ZEDA_ARRAY_CHUNK_MIN*6 );
  result4 = zArraySize(&array) == ZEDA_ARRAY_CHUNK_MIN*6 && zArrayCapacity(&array) == ZEDA_ARRAY_CHUNK_MIN*8;
  for( result5=true, i=0; i<=ZEDA_ARRAY_CHUNK_MIN; i++ )
    if( *zArrayElemNC(&array,i) != i ) result5 = false;
  zArrayExpand( &array, int, 3 );
  result6 = zArraySize(&array) == 3 && zArrayCapacity(&array) == ZEDA_ARRAY_CHUNK_MIN*8;
  buf = zArrayBuf(&array);
  zArrayExpand( &array, int, -1 );
  result7 = zArraySize(&array) == 3 && zArrayCapacity(&array) == ZEDA_ARRAY_CHUNK_MIN*8 && zArrayBuf(&array) == buf;
  n = 5;
  zArrayExpand( &array, int, n++ );
  result9 = zArraySize(&array) == 5 && n == 6;
  n = ZEDA_ARRAY_CHUNK_MIN*8+1;
  zArrayExpand( &array, int, n++ );
  result10 = zArraySize(&array) == ZEDA_ARRAY_CHUNK_MIN*8+1 && zArrayCapacity(&array) == ZEDA_ARRAY_CHUNK_MIN*16 && n == ZEDA_ARRAY_CHUNK_MIN*8+2;
  zArrayFree( &array );
  zArrayInit( &large_array );
  zArrayExpand( &large_array, large_t, INT_MAX );
  result8 = zArraySize(&large_array) == 0 && zArrayCapacity(&large_array) == 0 && zArrayBuf(&large_array) == NULL;
  zAssert( zArrayExpand (empty case), result1 );
  zAssert( zArrayExpand (up-to-capacity case), result2 );
  zAssert( zArrayExpand (doubling case), result3 );
  zAssert( zArrayExpand (multiple doubling case), result4 );
  zAssert( zArrayExpand (retaining contents), result5 );
  zAssert( zArrayExpand (shrinking case), result6 );
  zAssert( zArrayExpand (negative case), result7 );
  zAssert( zArrayExpand (allocation failure case), result8 );
  zAssert( zArrayExpand (single evaluation of size), result9 );
  zAssert( zArrayExpand (single evaluation of size in reallocation case), result10 );
}

void assert_array_append(void)
{
  int_array_t array1, array2;
  const int size = 5;
  int c, i;
  bool result = true;

  zArrayAlloc( &array1, int, 0 );
  zArrayAlloc( &array2, int, 0 );
  for( i=0; i<size; i++ ){
    c = i;
    zArrayAdd( &array1, int, &c );
    c = size + i;
    zArrayAdd( &array2, int, &c );
  }
  zArrayAppend( &array1, &array2, int );
  for( result=true, i=0; i<size*2; i++ ){
    c = *zArrayElemNC(&array1,i);
    if( c != i ) result = false;
  }
  zArrayFree( &array1 );
  zArrayFree( &array2 );
  zAssert( zArrayAppend, result );
}

void assert_array_delete(void)
{
  int_array_t array;
  const int size = 5;
  int i;
  bool result1, result2, result3;

  zArrayAlloc( &array, int, size );
  for( i=0; i<size; i++ ){
    *zArrayElemNC(&array,i) = i;
  }
  zArrayDelete( &array, int, 1 );
  result1 = zArraySize(&array) == size-1 && *zArrayElemNC(&array,0) == 0 && *zArrayElemNC(&array,1) == 2 && zArrayCapacity(&array) == size;
  zArrayDelete( &array, int, size );
  result2 = zArraySize(&array) == size-1 && *zArrayElemNC(&array,0) == 0 && *zArrayElemNC(&array,1) == 2 && zArrayCapacity(&array) == size;
  zArrayFree( &array );
  zArrayDelete( &array, int, 0 );
  result3 = zArraySize(&array) == 0 && zArrayCapacity(&array) == 0;
  zArrayFree( &array );

  zAssert( zArrayDelete, result1 );
  zAssert( zArrayDelete (invalid case), result2 );
  zAssert( zArrayDelete (empty case), result3 );
}

void assert_array_insert(void)
{
  int_array_t array;
  const int size = 5;
  int i, insertvalue = 100;

  zArrayAlloc( &array, int, size );
  for( i=0; i<size; i++ ){
    *zArrayElemNC(&array,i) = i;
  }
  zArrayInsert( &array, int, 1, &insertvalue );
  zAssert( zArrayInsert, zArraySize(&array) == size+1 && *zArrayTail(&array) == 0 && *zArrayElemNC(&array,1) == insertvalue );
  zArrayInsert( &array, int, 0, &insertvalue );
  zAssert( zArrayInsert (insertion to tail), zArraySize(&array) == size+2 && *zArrayTail(&array) == insertvalue );
  zArrayInsert( &array, int, zArraySize(&array), &insertvalue );
  zAssert( zArrayInsert (insertion to head), zArraySize(&array) == size+3 && *zArrayHead(&array) == insertvalue );
  zArrayInsert( &array, int, zArraySize(&array)+1, &insertvalue );
  zAssert( zArrayInsert (invalid case), zArraySize(&array) == size+3 );
  zArrayFree( &array );
}

void assert_array_clone(void)
{
  const int n = 1000;
  int i;
  int_array_t array, array_clone;
  int val;
  bool result = true;

  zArrayAlloc( &array, int, n );
  for( i=0; i<n; i++ ){
    val = zRandI(-100,100);
    zArraySetElemNC( &array, i, &val );
  }
  zArrayClone( int, &array, &array_clone );
  for( i=0; i<n; i++ ){
    if( *(int *)zArrayElemNC(&array,i) != *(int *)zArrayElemNC(&array_clone,i) ) result = false;
  }
  zArrayFree( &array );
  zArrayFree( &array_clone );
  zAssert( zArrayClone, result );
}

int cmp(void *v1, void *v2, void *dummy)
{
  if( *(int*)v1 > *(int*)v2 ) return 1;
  if( *(int*)v1 < *(int*)v2 ) return -1;
  return 0;
}

void assert_quicksort(void)
{
  const int n = 100;
  int i;
  int_array_t array;
  int val;
  bool result = true;

  zArrayAlloc( &array, int, n );
  for( i=0; i<n; i++ ){
    val = zRandI(-10,10);
    zArraySetElemNC( &array, i, &val );
  }
  zArrayQuickSort( &array, cmp, NULL );
  for( i=1; i<n; i++ )
    if( *zArrayElemNC(&array,i-1) > *zArrayElemNC(&array,i) ) result = false;
  zArrayFree( &array );
  zAssert( zArrayQuickSort, result );
}

/* comparator to count the number of comparisons */
int cmp_count(void *v1, void *v2, void *count)
{
  (*(long *)count)++;
  return cmp( v1, v2, NULL );
}

/* partially sorted patterns which are unevenly split by a pivot at the middle */
void gen_skewed_array(int *a, int n, int pattern)
{
  int i;

  for( i=0; i<n; i++ )
    switch( pattern ){
    case 0:  a[i] = i; break;                                   /* ascending */
    case 1:  a[i] = n - i; break;                               /* descending */
    case 2:  a[i] = abs( i - n/2 ); break;                      /* V-shaped */
    case 3:  a[i] = n/2 - abs( i - n/2 ); break;                /* inverted V-shaped */
    default: a[i] = i < n/2 ? 2*i : 2*(n-i)-1; break;           /* organ pipe */
    }
}

void assert_quicksort_skewed(void)
{
  const int n = 4096, log2n = 12, pattern_num = 5;
  int a[4096], b[4096], i, pattern;
  long count;
  bool result_sort = true, result_sort_count = true, result_select = true, result_select_count = true;

  for( pattern=0; pattern<pattern_num; pattern++ ){
    gen_skewed_array( a, n, pattern );
    memcpy( b, a, sizeof(int)*n );
    count = 0;
    zQuickSort( a, n, sizeof(int), cmp_count, &count );
    for( i=1; i<n; i++ )
      if( a[i-1] > a[i] ) result_sort = false;
    /* O(n log n): the middle pivot takes about n^2/4 comparisons for the inverted V-shaped array. */
    if( count > 3 * n * log2n ) result_sort_count = false;
    count = 0;
    if( *(int *)zQuickSelect( b, n, sizeof(int), n/2, cmp_count, &count ) != a[n/2] ) result_select = false;
    /* O(n) */
    if( count > 8 * n ) result_select_count = false;
  }
  zAssert( zQuickSort (skewed arrays), result_sort );
  zAssert( zQuickSort (number of comparisons for skewed arrays), result_sort_count );
  zAssert( zQuickSelect (skewed arrays), result_select );
  zAssert( zQuickSelect (number of comparisons for skewed arrays), result_select_count );
}

void assert_quick_median(void)
{
  int a[] = { 5, 1, 4, 2, 3, 0, 6 }, b[] = { 3, 0, 2, 1 };
  int n = 7;

  zAssert( zQuickMedian (odd case), *(int *)zQuickMedian( a, n++, sizeof(int), cmp, NULL ) == 3 && n == 8 );
  zAssert( zQuickMedian (even case), *(int *)zQuickMedian( b, 4, sizeof(int), cmp, NULL ) == 2 );
}

void assert_insertsort(void)
{
  const int n = 10;
  int i;
  int_array_t array;
  int val;
  bool result = true;

  zArrayAlloc( &array, int, n );
  zArrayResize( &array, 0 );
  for( i=0; i<n; i++ ){
    val = zRandI(-10,10);
    zArrayInsertSort( &array, &val, cmp, NULL );
  }
  for( i=1; i<n; i++ )
    if( *zArrayElemNC(&array,i-1) > *zArrayElemNC(&array,i) ) result = false;
  zArrayFree( &array );
  zAssert( zArrayInsertSort, result );
}

void assert_select(void)
{
  const int n = 1000;
  int i;
  int_array_t array, array_clone;
  int val;
  bool result1 = true, result2;

  zArrayAlloc( &array, int, n );
  for( i=0; i<n; i++ ){
    val = zRandI(-100,100);
    zArraySetElemNC( &array, i, &val );
  }
  zArrayClone( int, &array, &array_clone );
  zArrayQuickSort( &array_clone, cmp, NULL );

  for( i=0; i<n; i++ ){
    val = *(int *)zArraySelect( &array, i, cmp, NULL );
    if( val != *zArrayElemNC( &array_clone, i ) ) result1 = false;
  }
  result2 = zArraySelect( &array, n, cmp, NULL ) == NULL;

  zArrayFree( &array );
  zArrayFree( &array_clone );
  zAssert( zArraySelect, result1 );
  zAssert( zArraySelect (range over case), result2 );
}

void assert_median(void)
{
  const int n_max = 100;
  int i, n;
  int_array_t array;
  int val;
  bool result1, result2, result3, result4, result5, result6;

  result1 = result2 = result3 = result4 = result5 = result6 = true;
  /* odd members cases */
  for( n=0; n<n_max; n++ ){
    zArrayAlloc( &array, int, 2*n+1 );
    for( i=0; i<n; i++ ){
      val = -1;
      zArraySetElemNC( &array, i, &val );
    }
    val = 0;
    zArraySetElemNC( &array, n, &val );
    for( i=0; i<n; i++ ){
      val = 1;
      zArraySetElemNC( &array, n+i+1, &val );
    }
    result1 = *(int *)zArrayMedian( &array, cmp, NULL ) == 0;
    for( i=0; i<zArraySize(&array); i++ ){
      val = 0;
      zArraySetElemNC( &array, i, &val );
    }
    result2 = *(int *)zArrayMedian( &array, cmp, NULL ) == 0;
    for( i=0; i<zArraySize(&array); i++ ){
      val = i;
      zArraySetElemNC( &array, i, &val );
    }
    result3 = *(int *)zArrayMedian( &array, cmp, NULL ) == ( zArraySize(&array) - 1 ) / 2;
    zArrayFree( &array );
  }
  /* even members cases */
  for( n=1; n<n_max; n++ ){
    zArrayAlloc( &array, int, 2*n );
    for( i=0; i<n; i++ ){
      val = -1;
      zArraySetElemNC( &array, i, &val );
    }
    for( i=0; i<n; i++ ){
      val = 1;
      zArraySetElemNC( &array, n+i, &val );
    }
    result4 = *(int *)zArrayMedian( &array, cmp, NULL ) == 1;
    for( i=0; i<zArraySize(&array)-1; i++ ){
      val = 0;
      zArraySetElemNC( &array, i, &val );
    }
    val = 1;
    zArraySetElemNC( &array, i, &val );
    result5 = *(int *)zArrayMedian( &array, cmp, NULL ) == 0;
    for( i=0; i<zArraySize(&array); i++ ){
      val = i;
      zArraySetElemNC( &array, i, &val );
    }
    result6 = *(int *)zArrayMedian( &array, cmp, NULL ) == zArraySize(&array) / 2;
    zArrayFree( &array );
  }
  zAssert( zArrayMedian (odd members case), result1 );
  zAssert( zArrayMedian (odd members all equal case), result2 );
  zAssert( zArrayMedian (odd members ordered case), result3 );
  zAssert( zArrayMedian (even members case), result4 );
  zAssert( zArrayMedian (even members all equal case), result5 );
  zAssert( zArrayMedian (even members ordered case), result6 );
}

ZEDA_DEF_ARRAY2_CLASS( int_array2_t, int );

void assert_array2_elemsize(void)
{
  int_array2_t array;
  bool result1, result2;

  zArray2Alloc( &array, int, 0, 0 );
  result1 = zArrayElemSize(&array) == 0;
  zArray2Alloc( &array, int, 1, 1 );
  result2 = zArrayElemSize(&array) == sizeof(int);
  zArray2Free( &array );
  zAssert( zArray2ElemSize (invalid case), result1 );
  zAssert( zArray2ElemSize (valid case), result2 );
}

void assert_array2_resize(void)
{
  int_array2_t array;
  const int rowsize = 5, colsize = 3;
  bool result1, result2, result3, result4, result5;

  /* rowsize */
  zArray2Alloc( &array, int, rowsize, colsize );
  zArray2RowResize( &array, -1 );
  result1 = zArray2RowSize(&array) == zArray2RowCapacity(&array) &&
            zArray2ColSize(&array) == zArray2ColCapacity(&array);
  zArray2RowResize( &array, 0 );
  result2 = zArray2RowSize(&array) == 0;
  zArray2RowResize( &array, rowsize );
  result3 = zArray2RowSize(&array) == rowsize;
  zArray2RowResize( &array, rowsize*2 );
  result4 = zArray2RowSize(&array) == rowsize;
  zArray2RowResize( &array, 0 );
  zArray2ResetRowSize( &array );
  result5 = zArray2RowSize(&array) == zArray2RowCapacity(&array);
  zArray2Free( &array );
  zAssert( zArray2RowResize (negative case), result1 );
  zAssert( zArray2RowResize (zero case), result2 );
  zAssert( zArray2RowResize (up-to-capacity case), result3 );
  zAssert( zArray2RowResize (exceeded case), result4 );
  zAssert( zArray2ResetRowSize, result5 );
  /* colsize */
  zArray2Alloc( &array, int, rowsize, colsize );
  zArray2ColResize( &array, -1 );
  result1 = zArray2RowSize(&array) == zArray2RowCapacity(&array) &&
            zArray2ColSize(&array) == zArray2ColCapacity(&array);
  zArray2ColResize( &array, 0 );
  result2 = zArray2ColSize(&array) == 0;
  zArray2ColResize( &array, colsize );
  result3 = zArray2ColSize(&array) == colsize;
  zArray2ColResize( &array, colsize*2 );
  result4 = zArray2ColSize(&array) == colsize;
  zArray2ColResize( &array, 0 );
  zArray2ResetColSize( &array );
  result5 = zArray2ColSize(&array) == zArray2ColCapacity(&array);
  zArray2Free( &array );
  zAssert( zArray2ColResize (negative case), result1 );
  zAssert( zArray2ColResize (zero case), result2 );
  zAssert( zArray2ColResize (up-to-capacity case), result3 );
  zAssert( zArray2ColResize (exceeded case), result4 );
  zAssert( zArray2ResetColSize, result5 );
  /* rowsize & colsize */
  zArray2Alloc( &array, int, rowsize, colsize );
  zArray2Resize( &array, rowsize-1, colsize+1 );
  result1 = zArray2RowSize(&array) == rowsize && zArray2ColSize(&array) == colsize;
  zArray2Resize( &array, rowsize-1, colsize-1 );
  result2 = zArray2RowSize(&array) == rowsize-1 && zArray2ColSize(&array) == colsize-1;
  zArray2Resize( &array, 0, 0 );
  zArray2ResetSize( &array );
  result3 = zArray2RowSize(&array) == zArray2RowCapacity(&array) &&
            zArray2ColSize(&array) == zArray2ColCapacity(&array);
  zArray2Free( &array );
  zAssert( zArray2Resize (up-to-capacity case), result1 );
  zAssert( zArray2Resize (exceeded case), result2 );
  zAssert( zArray2ResetSize, result3 );
}

void assert_array2_pos_is_valid(void)
{
  int_array2_t array;
  int rowsize = 5, colsize = 3;
  bool result1, result2, result3, result4;

  zArray2Alloc( &array, int, rowsize, colsize );
  result1 = !zArray2PosIsValid( &array, -1, 0 );
  result2 = zArray2PosIsValid( &array, 0, 0 );
  result3 = zArray2PosIsValid( &array, rowsize-1, colsize-1 );
  result4 = !zArray2PosIsValid( &array, rowsize, colsize );
  zArray2Free( &array );
  zAssert( zArray2PosIsValid (negative case), result1 );
  zAssert( zArray2PosIsValid (zero case), result2 );
  zAssert( zArray2PosIsValid (maximum case), result3 );
  zAssert( zArray2PosIsValid (exceeded case), result4 );
}

void assert_array_single_evaluation(void)
{
  int_array_t array;
  int_array2_t array2;
  int n, m, val = 100;
  bool result1, result2, result3, result4, result5, result6, result7, result8;

  n = 5;
  zArrayAlloc( &array, int, n++ );
  result1 = zArraySize(&array) == 5 && zArrayCapacity(&array) == 5 && n == 6;
  n = 8;
  zArrayRealloc( &array, int, n++ );
  result2 = zArrayCapacity(&array) == 8 && n == 9;
  n = 1;
  zArrayInsert( &array, int, n++, &val );
  result3 = zArraySize(&array) == 6 && *zArrayElemNC(&array,1) == val && n == 2;
  n = 1;
  zArrayDelete( &array, int, n++ );
  result4 = zArraySize(&array) == 5 && n == 2;
  zArrayFree( &array );
  n = 3; m = 4;
  zArray2Alloc( &array2, int, n++, m++ );
  result5 = zArray2RowSize(&array2) == 3 && zArray2ColSize(&array2) == 4 && n == 4 && m == 5;
  n = 2;
  zArray2RowResize( &array2, n++ );
  result6 = zArray2RowSize(&array2) == 2 && n == 3;
  n = 2;
  zArray2ColResize( &array2, n++ );
  result7 = zArray2ColSize(&array2) == 2 && n == 3;
  n = 1; m = 1;
  zArray2Resize( &array2, n++, m++ );
  result8 = zArray2RowSize(&array2) == 1 && zArray2ColSize(&array2) == 1 && n == 2 && m == 2;
  zArray2Free( &array2 );
  zAssert( zArrayAlloc (single evaluation of capacity), result1 );
  zAssert( zArrayRealloc (single evaluation of capacity), result2 );
  zAssert( zArrayInsert (single evaluation of position), result3 );
  zAssert( zArrayDelete (single evaluation of position), result4 );
  zAssert( zArray2Alloc (single evaluation of sizes), result5 );
  zAssert( zArray2RowResize (single evaluation of size), result6 );
  zAssert( zArray2ColResize (single evaluation of size), result7 );
  zAssert( zArray2Resize (single evaluation of sizes), result8 );
}

void assert_array_mode(void)
{
  int_array_t array, array2;
  int buf[4] = { 0, 1, 2, 3 }, val = 4;
  bool result_init, result_alloc, result_free, result_assign, result_free_borrowed;
  bool result_realloc, result_expand, result_add, result_insert, result_append, result_move, result_clone, result_add_none;

  zArrayInit( &array );
  result_init = array.mode == ZEDA_ARRAY_NONE && !zArrayIsAllocated(&array) && !zArrayIsBorrowed(&array);
  zArrayAlloc( &array, int, 4 );
  result_alloc = zArrayIsAllocated(&array) && zArrayCapacity(&array) == 4;
  zArrayFree( &array );
  result_free = array.mode == ZEDA_ARRAY_NONE && !zArrayBuf(&array) && zArrayCapacity(&array) == 0;
  /* borrow a buffer on the stack */
  zArrayAssign( &array, 4, buf );
  result_assign = zArrayIsBorrowed(&array) && zArrayBuf(&array) == buf && zArraySize(&array) == 4;
  /* operations which need to reallocate the buffer fail */
  zArrayRealloc( &array, int, 8 );
  result_realloc = zArrayIsBorrowed(&array) && zArrayBuf(&array) == buf && zArrayCapacity(&array) == 4;
  zArrayResize( &array, 2 );
  zArrayExpand( &array, int, 3 ); /* within the capacity */
  result_expand = zArraySize(&array) == 3;
  zArrayExpand( &array, int, 5 ); /* beyond the capacity */
  result_expand = result_expand && zArraySize(&array) == 3 && zArrayBuf(&array) == buf;
  zArrayAdd( &array, int, &val ); /* within the capacity */
  result_add = zArraySize(&array) == 4 && buf[3] == 4;
  zArrayAdd( &array, int, &val ); /* beyond the capacity */
  result_add = result_add && zArraySize(&array) == 4 && zArrayBuf(&array) == buf;
  zArrayResize( &array, 3 );
  zArrayInsert( &array, int, 0, &val ); /* within the capacity */
  result_insert = zArraySize(&array) == 4 && buf[0] == 4 && buf[1] == 0;
  zArrayInsert( &array, int, 0, &val ); /* beyond the capacity */
  result_insert = result_insert && zArraySize(&array) == 4 && zArrayBuf(&array) == buf;
  zArrayAlloc( &array2, int, 2 );
  zArrayAppend( &array, &array2, int );
  result_append = zArraySize(&array) == 4 && zArrayBuf(&array) == buf;
  /* clone of a borrowed array is allocated */
  zArrayFree( &array2 );
  zArrayClone( int, &array, &array2 );
  result_clone = zArrayIsAllocated(&array2) && zArrayBuf(&array2) != buf && *zArrayElemNC(&array2,0) == 4;
  zArrayFree( &array2 );
  /* the mode moves with the buffer */
  zArrayMoveTo( &array, &array2 );
  result_move = zArrayIsBorrowed(&array2) && zArrayBuf(&array2) == buf && array.mode == ZEDA_ARRAY_NONE;
  /* freeing a borrowed array does not free the buffer */
  zArrayFree( &array2 );
  result_free_borrowed = array2.mode == ZEDA_ARRAY_NONE && !zArrayBuf(&array2) && buf[0] == 4;
  /* an empty array is allocated by adding a member */
  zArrayAdd( &array, int, &val );
  result_add_none = zArrayIsAllocated(&array) && zArraySize(&array) == 1;
  zArrayFree( &array );

  zAssert( zArrayInit (mode), result_init );
  zAssert( zArrayAlloc (mode), result_alloc );
  zAssert( zArrayFree (mode), result_free );
  zAssert( zArrayAssign (mode), result_assign );
  zAssert( zArrayRealloc (borrowed case), result_realloc );
  zAssert( zArrayExpand (borrowed case), result_expand );
  zAssert( zArrayAdd (borrowed case), result_add );
  zAssert( zArrayInsert (borrowed case), result_insert );
  zAssert( zArrayAppend (borrowed case), result_append );
  zAssert( zArrayClone (borrowed case), result_clone );
  zAssert( zArrayMoveTo (borrowed case), result_move );
  zAssert( zArrayFree (borrowed case), result_free_borrowed );
  zAssert( zArrayAdd (empty case), result_add_none );
}

void assert_array2_mode(void)
{
  int_array2_t array, array2;
  int buf[6] = { 0, 1, 2, 3, 4, 5 };
  bool result_init, result_alloc, result_free, result_assign, result_clone, result_free_borrowed;

  zArray2Init( &array );
  result_init = array.mode == ZEDA_ARRAY_NONE;
  zArray2Alloc( &array, int, 2, 3 );
  result_alloc = zArray2IsAllocated(&array);
  zArray2Free( &array );
  result_free = array.mode == ZEDA_ARRAY_NONE && !zArray2Buf(&array);
  zArray2Assign( &array, 2, 3, buf );
  result_assign = zArray2IsBorrowed(&array) && *zArray2ElemNC(&array,1,2) == 5;
  zArray2Clone( int, &array, &array2 );
  result_clone = zArray2IsAllocated(&array2) && zArray2Buf(&array2) != buf && *zArray2ElemNC(&array2,1,2) == 5;
  zArray2Free( &array2 );
  zArray2Free( &array );
  result_free_borrowed = array.mode == ZEDA_ARRAY_NONE && !zArray2Buf(&array) && buf[5] == 5;
  zAssert( zArray2Init (mode), result_init );
  zAssert( zArray2Alloc (mode), result_alloc );
  zAssert( zArray2Free (mode), result_free );
  zAssert( zArray2Assign (mode), result_assign );
  zAssert( zArray2Clone (borrowed case), result_clone );
  zAssert( zArray2Free (borrowed case), result_free_borrowed );
}

int main(void)
{
  zRandInit();
  assert_array_elemsize();
  assert_array_resize();
  assert_array_pos_is_valid();
  assert_array_move();
  assert_array_add();
  assert_array_expand();
  assert_array_append();
  assert_array_delete();
  assert_array_insert();
  assert_array_clone();
  assert_quicksort();
  assert_insertsort();
  assert_select();
  assert_quicksort_skewed();
  assert_quick_median();
  assert_median();
  assert_array2_elemsize();
  assert_array2_resize();
  assert_array2_pos_is_valid();
  assert_array_single_evaluation();
  assert_array_mode();
  assert_array2_mode();
  return EXIT_SUCCESS;
}
