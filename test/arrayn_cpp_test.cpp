#include <type_traits>
#include <zeda/zeda.h>

ZEDA_DEF_ARRAY_N_CLASS( int_arrayn_t, int );

static void fill3(int_arrayn_t &array)
{
  for(int i=0; i<array.size[0]; i++ )
    for(int j=0; j<array.size[1]; j++ )
      for(int k=0; k<array.size[2]; k++ )
        *zArrayNElem3NC( &array, i, j, k ) = i*100 + j*10 + k;
}

static bool check3(const int_arrayn_t &array, int i0, int j0, int k0)
{
  int idx[3];
  for( idx[0]=0; idx[0]<array.size[0]; idx[0]++ )
    for( idx[1]=0; idx[1]<array.size[1]; idx[1]++ )
      for( idx[2]=0; idx[2]<array.size[2]; idx[2]++ )
        if( *array.get( idx ) != (idx[0]+i0)*100 + (idx[1]+j0)*10 + idx[2]+k0 ) return false;
  return true;
}

void assert_arrayn_ctor(void)
{
  int size[] = { 2, 3, 4 }, stride[] = { 12, 4, 1 }, buf[24];
  int_arrayn_t empty;
  int_arrayn_t array( 3, size );
  int_arrayn_t borrow( 3, size, stride, buf );

  zAssert( C++::zArrayN (default constructor), empty.mode == ZEDA_ARRAY_NONE && empty.elemNum() == 0 && !empty.size );
  zAssert( C++::zArrayN (allocating constructor), array.isAllocated() && array.sizeIs( 3, size ) && array.elemNum() == 24 );
  zAssert( C++::zArrayN (borrowing constructor), borrow.isBorrowed() && borrow.buf == buf && borrow.sizeIsEqual( array ) );
  zAssert( C++::zArrayN (copy not available),
    !std::is_copy_constructible<int_arrayn_t>::value && !std::is_copy_assignable<int_arrayn_t>::value );
}

void assert_arrayn_methods(void)
{
  int size[] = { 3, 4, 5 }, capacity[] = { 3, 6, 5 }, size_slice[] = { 3, 2, 5 };
  int idx_out[] = { 0, 4, 0 }, val = -1;
  int_arrayn_t array, view, clone, moved;
  bool result_alloc, result_view, result_clone, result_copy, result_move, result_insert, result_reserve;

  result_alloc = array.alloc( 3, size, capacity ) && array.capacity[1] == 6 && array.stride[0] == 30;
  fill3( array );
  result_view = view.select( array, 1, 2 ) && view.rank == 2 && *zArrayNElem2NC( &view, 1, 3 ) == 123 &&
    view.slice( array, 1, 1, 2 ) && view.sizeIs( 3, size_slice ) && check3( view, 0, 1, 0 ) &&
    !array.get( idx_out ) && !view.select( view, 0, 0 );
  result_clone = view.clone( clone ) && clone.isAllocated() && check3( clone, 0, 1, 0 );
  fill3( clone ); /* (i,j,k) of clone = (i,j+1,k) of array */
  result_copy = !clone.copy( array ) && clone.copy( view ) && check3( array, 0, 0, 0 ) == false;
  clone.moveto( moved );
  result_move = clone.mode == ZEDA_ARRAY_NONE && moved.sizeIs( 3, size_slice );
  result_insert = array.insert( 1, 0, 2, &val ) && array.size[1] == 6 && *zArrayNElem3NC( &array, 2, 1, 4 ) == -1 &&
    array._delete( 1, 0, 2 ) && array.sizeIs( 3, size ) && !array.insert( 1, 0, 3, &val );
  result_reserve = array.reserve( 2, 8 ) && array.stride[1] == 8 && array.shrink() && array.stride[0] == 20 &&
    *zArrayNElem3NC( &array, 2, 3, 4 ) == 234;
  zAssert( C++::zArrayN.alloc, result_alloc );
  zAssert( C++::zArrayN.select/slice/get, result_view );
  zAssert( C++::zArrayN.clone, result_clone );
  zAssert( C++::zArrayN.copy, result_copy );
  zAssert( C++::zArrayN.moveto, result_move );
  zAssert( C++::zArrayN.insert/_delete, result_insert );
  zAssert( C++::zArrayN.reserve/shrink, result_reserve );
}

void assert_arrayn_destructor(void)
{
  int size[] = { 2, 3 }, stride[] = { 3, 1 }, buf[6];
  /* the dimensions and the buffer are freed by the destructor (check it with AddressSanitizer). */
  int_arrayn_t *array = new int_arrayn_t( 2, size );
  int_arrayn_t *view = new int_arrayn_t( 2, size, stride, buf );
  bool result = array->isAllocated() && view->isBorrowed();
  delete array;
  delete view;
  zAssert( C++::zArrayN (destructor), result );
}

int main(void)
{
  zEchoOff();
  assert_arrayn_ctor();
  assert_arrayn_methods();
  assert_arrayn_destructor();
  return EXIT_SUCCESS;
}
