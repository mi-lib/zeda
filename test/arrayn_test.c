#include <zeda/zeda.h>

typedef struct{
  double x;
  int i;
} elem_t;

ZEDA_DEF_ARRAY_N_CLASS( elem_arrayn_t, elem_t );
ZEDA_DEF_ARRAY_N_CLASS( int_arrayn_t, int );

#define VAL(i,j,k) ( (i)*100 + (j)*10 + (k) )

/* fill an array of rank 3 with VAL(i,j,k). */
static void arrayn_fill3(int_arrayn_t *array)
{
  int i, j, k;

  for( i=0; i<zArrayNSize(array,0); i++ )
    for( j=0; j<zArrayNSize(array,1); j++ )
      for( k=0; k<zArrayNSize(array,2); k++ )
        *zArrayNElem3NC( array, i, j, k ) = VAL(i,j,k);
}

/* check if an array of rank 3 has VAL(i+i0,j+j0,k+k0). */
static bool arrayn_check3(int_arrayn_t *array, int i0, int j0, int k0)
{
  int i, j, k;

  for( i=0; i<zArrayNSize(array,0); i++ )
    for( j=0; j<zArrayNSize(array,1); j++ )
      for( k=0; k<zArrayNSize(array,2); k++ )
        if( *zArrayNElem3NC( array, i, j, k ) != VAL(i+i0,j+j0,k+k0) ) return false;
  return true;
}

static bool arrayn_is_empty(void *array)
{
  _zArrayN *a = (_zArrayN *)array;
  return a->mode == ZEDA_ARRAY_NONE && a->rank == 0 && !a->size && !a->capacity && !a->stride && !a->buf;
}

void assert_arrayn_alloc(void)
{
  int_arrayn_t array;
  elem_arrayn_t earray;
  int size[] = { 2, 3, 4 }, capacity[] = { 3, 1, 5 }, size_neg[] = { 2, -1, 4 };
  int i, n;
  bool result_init, result_alloc = true, result_capacity, result_rank0, result_list, result_self, result_invalid = true;

  zArrayNInit( &array );
  zArrayNInit( &earray );
  result_init = arrayn_is_empty( &array ) && zArrayNElemNum(&array) == 0 && zArrayNRowNum(&array) == 0;
  /* allocation */
  if( !zArrayNAlloc( &array, 3, size ) || !zArrayNIsAllocated(&array) || zArrayNRank(&array) != 3 ||
      !zArrayNSizeIs( &array, 3, size ) || zArrayNElemNum(&array) != 24 || zArrayNRowNum(&array) != 6 ||
      zArrayNStride(&array,0) != 12 || zArrayNStride(&array,1) != 4 || zArrayNStride(&array,2) != 1 ) result_alloc = false;
  for( i=0; i<24; i++ )
    if( zArrayNBuf(&array)[i] != 0 ) result_alloc = false;
  /* allocation with capacities (a capacity smaller than the size is replaced with the size) */
  zArrayNAllocCapacity( &array, 3, size, capacity );
  result_capacity = zArrayNSizeIs( &array, 3, size ) &&
    zArrayNCapacity(&array,0) == 3 && zArrayNCapacity(&array,1) == 3 && zArrayNCapacity(&array,2) == 5 &&
    zArrayNStride(&array,0) == 15 && zArrayNStride(&array,1) == 5 && zArrayNStride(&array,2) == 1 &&
    zArrayNCapacityLeft(&array,0) == 1 && zArrayNCapacityLeft(&array,2) == 1;
  /* rank 0 */
  zArrayNAlloc( &earray, 0, NULL );
  result_rank0 = zArrayNIsAllocated(&earray) && zArrayNRank(&earray) == 0 && !earray.size &&
    zArrayNBuf(&earray) && zArrayNElemNum(&earray) == 1 && zArrayNRowNum(&earray) == 1 &&
    zArrayNBuf(&earray)->x == 0 && zArrayNBuf(&earray)->i == 0;
  zArrayNFree( &earray );
  if( !arrayn_is_empty( &earray ) ) result_rank0 = false;
  /* list */
  result_list = zArrayNAllocList( &earray, zArrayNElemSize(&earray), 2, 4, 5 ) &&
    zArrayNRank(&earray) == 2 && zArrayNSize(&earray,0) == 4 && zArrayNSize(&earray,1) == 5;
  zArrayNFree( &earray );
  /* reallocation with its own sizes */
  arrayn_fill3( &array );
  result_self = zArrayNAlloc( &array, array.rank, array.size ) && zArrayNSizeIs( &array, 3, size ) &&
    zArrayNCapacity(&array,0) == 2 && zArrayNStride(&array,0) == 12;
  /* invalid cases */
  zEchoOff();
  if( zArrayNAlloc( &array, -1, size ) || !arrayn_is_empty( &array ) ) result_invalid = false;
  if( zArrayNAlloc( &array, 3, size_neg ) || !arrayn_is_empty( &array ) ) result_invalid = false;
  n = 0x10000;
  if( zArrayNAllocList( &array, zArrayNElemSize(&array), 3, n, n, n ) || !arrayn_is_empty( &array ) ) result_invalid = false;
  zEchoOn();
  zArrayNFree( &array );
  zAssert( zArrayNInit, result_init );
  zAssert( zArrayNAlloc, result_alloc );
  zAssert( zArrayNAllocCapacity, result_capacity );
  zAssert( zArrayNAlloc (rank 0), result_rank0 );
  zAssert( zArrayNAllocList, result_list );
  zAssert( zArrayNAlloc (with its own sizes), result_self );
  zAssert( zArrayNAlloc (invalid cases), result_invalid );
}

void assert_arrayn_elem(void)
{
  int_arrayn_t array;
  int size[] = { 2, 3, 4 }, capacity[] = { 2, 4, 6 };
  int idx[3], idx_out[] = { 1, 3, 0 }, idx_neg[] = { 0, -1, 0 };
  bool result = true, result_out;

  zArrayNInit( &array );
  zArrayNAllocCapacity( &array, 3, size, capacity );
  arrayn_fill3( &array );
  for( idx[0]=0; idx[0]<2; idx[0]++ )
    for( idx[1]=0; idx[1]<3; idx[1]++ )
      for( idx[2]=0; idx[2]<4; idx[2]++ )
        if( *zArrayNElem( &array, idx ) != VAL(idx[0],idx[1],idx[2]) ||
            zArrayNElemNC( &array, idx ) != zArrayNElem3NC( &array, idx[0], idx[1], idx[2] ) ) result = false;
  result_out = !zArrayNElem( &array, idx_out ) && !zArrayNElem( &array, idx_neg );
  zArrayNFree( &array );
  result_out = result_out && !zArrayNElem( &array, idx_neg );
  zAssert( zArrayNElem, result );
  zAssert( zArrayNElem (out of range), result_out );
}

void assert_arrayn_view(void)
{
  int_arrayn_t array, view, view2;
  int size[] = { 3, 4, 5 }, capacity[] = { 3, 6, 7 };
  int buf[24], size_assign[] = { 2, 3 }, stride_assign[] = { 12, 2 };
  int i, j;
  bool result_select = true, result_slice = true, result_select2 = true, result_assign = true, result_invalid = true;

  zArrayNInit( &array );
  zArrayNInit( &view );
  zArrayNInit( &view2 );
  zArrayNAllocCapacity( &array, 3, size, capacity );
  arrayn_fill3( &array );
  /* select along each axis, repeated on the same view */
  for( i=0; i<3; i++ ){
    if( !zArrayNSelect( &array, 1, i, &view ) || !zArrayNIsBorrowed(&view) || zArrayNRank(&view) != 2 ||
        zArrayNSize(&view,0) != 3 || zArrayNSize(&view,1) != 5 ){
      result_select = false;
      continue;
    }
    for( j=0; j<15; j++ )
      if( *zArrayNElem2NC( &view, j/5, j%5 ) != VAL(j/5,i,j%5) ) result_select = false;
  }
  /* select to rank 0 */
  if( !zArrayNSelect( &view, 0, 2, &view2 ) || !zArrayNSelect( &view2, 0, 4, &view ) ||
      zArrayNRank(&view) != 0 || zArrayNElemNum(&view) != 1 || *zArrayNBuf(&view) != VAL(2,2,4) ) result_select2 = false;
  /* slice */
  if( !zArrayNSlice( &array, 2, 1, 3, &view ) || !zArrayNIsBorrowed(&view) || zArrayNRank(&view) != 3 ||
      zArrayNSize(&view,2) != 3 || zArrayNCapacity(&view,2) != 3 || !arrayn_check3( &view, 0, 0, 1 ) ) result_slice = false;
  if( !zArrayNSlice( &view, 0, 1, 2, &view2 ) || !arrayn_check3( &view2, 1, 0, 1 ) ) result_slice = false;
  /* assign a buffer with strides */
  for( i=0; i<24; i++ ) buf[i] = i;
  if( !zArrayNAssign( &view, 2, size_assign, stride_assign, buf ) || !zArrayNIsBorrowed(&view) ) result_assign = false;
  for( i=0; i<2; i++ )
    for( j=0; j<3; j++ )
      if( *zArrayNElem2NC( &view, i, j ) != i*12 + j*2 ) result_assign = false;
  if( !zArrayNAssignContiguous( &view, 2, size_assign, buf ) ||
      zArrayNStride(&view,0) != 3 || zArrayNStride(&view,1) != 1 || *zArrayNElem2NC( &view, 1, 2 ) != 5 ) result_assign = false;
  /* invalid cases */
  zEchoOff();
  if( zArrayNSelect( &array, 3, 0, &view ) || !arrayn_is_empty( &view ) ) result_invalid = false;
  if( zArrayNSelect( &array, 0, 3, &view ) || !arrayn_is_empty( &view ) ) result_invalid = false;
  if( zArrayNSlice( &array, 1, 2, 3, &view ) || !arrayn_is_empty( &view ) ) result_invalid = false;
  if( zArrayNSlice( &array, 1, 0, 1, &array ) || !zArrayNIsAllocated(&array) ) result_invalid = false;
  zEchoOn();
  zArrayNFree( &view );
  zArrayNFree( &view2 );
  zArrayNFree( &array );
  zAssert( zArrayNSelect, result_select );
  zAssert( zArrayNSelect (to rank 0), result_select2 );
  zAssert( zArrayNSlice, result_slice );
  zAssert( zArrayNAssign, result_assign );
  zAssert( zArrayNSelect/zArrayNSlice (invalid cases), result_invalid );
}

void assert_arrayn_copy(void)
{
  int_arrayn_t array, view, clone, copy;
  int size[] = { 3, 4, 5 }, capacity[] = { 4, 6, 7 }, size2[] = { 3, 2, 5 }, size3[] = { 3, 2, 4 };
  bool result_clone, result_clone_view, result_copy, result_mismatch, result_move;

  zArrayNInit( &array );
  zArrayNInit( &view );
  zArrayNInit( &clone );
  zArrayNInit( &copy );
  zArrayNAllocCapacity( &array, 3, size, capacity );
  arrayn_fill3( &array );
  result_clone = zArrayNClone( &array, &clone ) && zArrayNIsAllocated(&clone) && zArrayNSizeIsEqual( &array, &clone ) &&
    zArrayNCapacity(&clone,1) == 6 && arrayn_check3( &clone, 0, 0, 0 );
  zArrayNSlice( &array, 1, 1, 2, &view );
  result_clone_view = zArrayNClone( &view, &clone ) && zArrayNIsAllocated(&clone) && zArrayNSizeIs( &clone, 3, size2 ) &&
    zArrayNCapacity(&clone,1) == 2 && zArrayNStride(&clone,0) == 10 && arrayn_check3( &clone, 0, 1, 0 );
  zArrayNAlloc( &copy, 3, size2 );
  result_copy = zArrayNCopy( &view, &copy ) && arrayn_check3( &copy, 0, 1, 0 );
  zEchoOff();
  zArrayNAlloc( &copy, 3, size3 );
  result_mismatch = !zArrayNCopy( &view, &copy ) && !zArrayNSizeIsEqual( &view, &copy );
  zEchoOn();
  zArrayNMoveTo( &clone, &copy );
  result_move = arrayn_is_empty( &clone ) && zArrayNSizeIs( &copy, 3, size2 ) && arrayn_check3( &copy, 0, 1, 0 );
  zArrayNFree( &array );
  zArrayNFree( &view );
  zArrayNFree( &clone );
  zArrayNFree( &copy );
  zAssert( zArrayNClone, result_clone );
  zAssert( zArrayNClone (view), result_clone_view );
  zAssert( zArrayNCopy, result_copy );
  zAssert( zArrayNCopy (size mismatch), result_mismatch );
  zAssert( zArrayNMoveTo, result_move );
}

void assert_arrayn_rows(void)
{
  int_arrayn_t array, view;
  zArrayNRows rows;
  int size[] = { 3, 4, 5 }, capacity[] = { 3, 4, 7 };
  int i, j, n, sum, sum_ref;
  int *p;
  bool result_axis, result_scan = true, result_rowbuf = true;

  zArrayNInit( &array );
  zArrayNInit( &view );
  zArrayNAlloc( &array, 3, size );
  arrayn_fill3( &array );
  result_axis = zArrayNUniformAxis(&array) == 0;
  zArrayNAllocCapacity( &array, 3, size, capacity );
  arrayn_fill3( &array );
  result_axis = result_axis && zArrayNUniformAxis(&array) == 2;
  zArrayNSlice( &array, 0, 1, 2, &view );
  result_axis = result_axis && zArrayNUniformAxis(&view) == 2;
  zArrayNSelect( &array, 2, 3, &view );
  result_axis = result_axis && zArrayNUniformAxis(&view) == 0 && zArrayNRowStride(&view) == 7; /* uniform stride 7 over both axes */
  zArrayNSelect( &array, 1, 0, &view );
  result_axis = result_axis && zArrayNUniformAxis(&view) == 1; /* strides 28 and 1 */
  /* scan an array and a view, and compare the sum with the reference */
  for( n=0; n<2; n++ ){
    if( n == 1 ) zArrayNSlice( &array, 1, 1, 2, &view );
    sum = sum_ref = 0;
    zArrayNRows1( &rows, &view );
    if( rows.num * rows.len != zArrayNElemNum(&view) ) result_scan = false;
    for( i=0; i<rows.num; i++ )
      for( p=zArrayNRowsBuf(&rows,&view,i), j=0; j<rows.len; j++, p+=zArrayNRowStride(&view) ) sum += *p;
    for( i=0; i<zArrayNRowNum(&view); i++ )
      for( p=zArrayNRowBufNC(&view,i), j=0; j<zArrayNRowLen(&view); j++, p+=zArrayNRowStride(&view) ) sum_ref += *p;
    if( sum != sum_ref || sum == 0 ) result_scan = false;
  }
  for( i=0; i<zArrayNRowNum(&array); i++ )
    if( *zArrayNRowBufNC(&array,i) != VAL(i/4,i%4,0) ) result_rowbuf = false;
  zArrayNFree( &array );
  zArrayNFree( &view );
  zAssert( zArrayNUniformAxis, result_axis );
  zAssert( zArrayNRows1, result_scan );
  zAssert( zArrayNRowBufNC, result_rowbuf );
}

void assert_arrayn_insert_delete(void)
{
  elem_arrayn_t array, view;
  elem_t val = { 0.5, -1 };
  int size[] = { 2, 3, 2 }, capacity[] = { 2, 5, 2 }, size_new[] = { 2, 5, 2 }, size_del[] = { 2, 2, 2 };
  int i, j, k, n;
  bool result_insert = true, result_delete = true, result_capacity, result_view;

  zArrayNInit( &array );
  zArrayNInit( &view );
  zArrayNAllocCapacity( &array, 3, size, capacity );
  for( n=0, i=0; i<2; i++ )
    for( j=0; j<3; j++ )
      for( k=0; k<2; k++, n++ ) zArrayNElem3NC( &array, i, j, k )->i = n;
  if( !zArrayNInsert( &array, 1, 1, 2, &val ) || !zArrayNSizeIs( &array, 3, size_new ) ) result_insert = false;
  for( n=0, i=0; i<2; i++ )
    for( j=0; j<5; j++ )
      for( k=0; k<2; k++ ){
        if( j == 1 || j == 2 ){
          if( zArrayNElem3NC( &array, i, j, k )->i != -1 || zArrayNElem3NC( &array, i, j, k )->x != 0.5 ) result_insert = false;
        } else
          if( zArrayNElem3NC( &array, i, j, k )->i != n++ ) result_insert = false;
      }
  zEchoOff();
  result_capacity = !zArrayNInsert( &array, 1, 0, 1, &val ) && zArrayNSizeIs( &array, 3, size_new );
  zEchoOn();
  if( !zArrayNDelete( &array, 1, 0, 3 ) || !zArrayNSizeIs( &array, 3, size_del ) ) result_delete = false;
  for( n=0, i=0; i<2; i++ )
    for( j=0; j<2; j++ )
      for( k=0; k<2; k++, n++ )
        if( zArrayNElem3NC( &array, i, j, k )->i != i*6 + (j+1)*2 + k ) result_delete = false;
  zArrayNSlice( &array, 1, 0, 1, &view );
  zEchoOff();
  result_view = !zArrayNInsert( &view, 0, 0, 0, &val ) && !zArrayNDelete( &view, 0, 0, 0 ) &&
    !zArrayNReserve( &view, 0, 10 ) && !zArrayNShrink( &view );
  zEchoOn();
  zArrayNFree( &array );
  zArrayNFree( &view );
  zAssert( zArrayNInsert, result_insert );
  zAssert( zArrayNInsert (capacity not enough), result_capacity );
  zAssert( zArrayNDelete, result_delete );
  zAssert( zArrayNInsert/zArrayNDelete/zArrayNReserve/zArrayNShrink (borrowed), result_view );
}

void assert_arrayn_reserve_shrink(void)
{
  int_arrayn_t array;
  int size[] = { 3, 4, 5 };
  bool result_reserve, result_shrink;

  zArrayNInit( &array );
  zArrayNAlloc( &array, 3, size );
  arrayn_fill3( &array );
  result_reserve = zArrayNReserve( &array, 1, 9 ) && zArrayNReserve( &array, 2, 6 ) &&
    zArrayNReserve( &array, 2, 3 ) && /* nothing happens */
    zArrayNSizeIs( &array, 3, size ) && zArrayNCapacity(&array,1) == 9 && zArrayNCapacity(&array,2) == 6 &&
    zArrayNStride(&array,0) == 54 && zArrayNStride(&array,1) == 6 && arrayn_check3( &array, 0, 0, 0 );
  result_shrink = zArrayNShrink( &array ) && zArrayNCapacity(&array,1) == 4 && zArrayNCapacity(&array,2) == 5 &&
    zArrayNStride(&array,0) == 20 && arrayn_check3( &array, 0, 0, 0 );
  zArrayNFree( &array );
  zAssert( zArrayNReserve, result_reserve );
  zAssert( zArrayNShrink, result_shrink );
}

int main(void)
{
  assert_arrayn_alloc();
  assert_arrayn_elem();
  assert_arrayn_view();
  assert_arrayn_copy();
  assert_arrayn_rows();
  assert_arrayn_insert_delete();
  assert_arrayn_reserve_shrink();
  return EXIT_SUCCESS;
}
