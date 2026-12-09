#include <zeda/zeda.h>
#include <type_traits>

#define N 5

ZEDA_DEF_RING_CLASS( int_ring_array_t, int );

void assert_ring_constructor(void)
{
  int_ring_array_t ira;

  zAssert( C++::zRing (constructor), zRingSize(&ira) == 0 && ira.head == 0 && zRingBuf(&ira) == NULL );
}

void assert_ring_destructor(void)
{
  int_ring_array_t *ira;
  bool result = true;

  /* the buffer allocated by zRingAlloc is freed by the destructor (check it with AddressSanitizer). */
  ira = new int_ring_array_t;
  zRingAlloc( ira, int, N );
  if( zRingSize(ira) != N || !zRingBuf(ira) ) result = false;
  delete ira;
  /* the destructor does nothing after zRingFree. */
  ira = new int_ring_array_t;
  zRingAlloc( ira, int, N );
  zRingFree( ira );
  if( zRingSize(ira) != 0 || zRingBuf(ira) ) result = false;
  delete ira;
  zAssert( C++::zRing (destructor), result );
}

void assert_ring_copy(void)
{
  zAssert( C++::zRing (copy not available),
    !std::is_copy_constructible<int_ring_array_t>::value && !std::is_copy_assignable<int_ring_array_t>::value );
}

int main(void)
{
  assert_ring_constructor();
  assert_ring_destructor();
  assert_ring_copy();
  return EXIT_SUCCESS;
}
