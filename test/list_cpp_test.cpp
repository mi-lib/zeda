#include <zeda/zeda.h>
#include <type_traits>

void assert_list_copy(void)
{
  zAssert( C++::zList (copy not available),
    !std::is_copy_constructible<zIntList>::value && !std::is_copy_assignable<zIntList>::value );
}

void assert_list_move(void)
{
  zIntList src, dest;
  zIntListCell *cp;
  int i = 0;
  bool result;

  zIntListAdd( &src, 1 );
  zIntListAdd( &src, 2 );
  zListMoveTo( &src, &dest );
  result = src.isEmpty() && src.head() == &src.root && zListSize(&dest) == 2;
  zListForEach( &dest, cp ) i += cp->data;
  zAssert( C++::zList (zListMoveTo), result && i == 3 );
  zListDestroy( zIntListCell, &dest );
}

int main(void)
{
  assert_list_copy();
  assert_list_move();
  return EXIT_SUCCESS;
}
