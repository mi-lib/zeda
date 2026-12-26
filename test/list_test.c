#include <zeda/zeda.h>

void gen_intlist(zIntList *list, int from, int to)
{
  int i;

  zListInit( list );
  for( i=from; i<=to; i++ )
    zIntListAdd( list, i );
}

void gen_intlist_rand(zIntList *list, int n, int imin, int imax)
{
  int i;

  zListInit( list );
  for( i=0; i<n; i++ )
    zIntListAdd( list, zRandI(imin,imax) );
}

#define SIZE 10

void assert_list_item(void)
{
  zIntList list;
  zIntListCell *cp;
  int i;
  bool result = true;

  gen_intlist( &list, 0, SIZE-1 );
  for( i=0; i<zListSize(&list); i++ ){
    zListItem( &list, i, &cp );
    if( cp->data != i ) result = false;
  }
  zAssert( zListItem, result );
  i = SIZE - 2;
  zListItem( &list, i++, &cp );
  zAssert( zListItem (single evaluation of index), cp && cp->data == SIZE-2 && i == SIZE-1 );
  zListDestroy( zIntListCell, &list );
}

typedef struct{
  Z_NAMED_CLASS;
  int val;
} namedint_t;
ZEDA_DEF_LIST_CLASS( namedint_list_t, namedint_cell_t, namedint_t );

void assert_list_name_find(void)
{
  namedint_list_t list;
  namedint_cell_t *cp;
  int i, val;
  char buf[4];
  bool result1 = true;
  bool result2 = true;

  zListInit( &list );
  for( i=0; i<SIZE; i++ ){
    cp = zAlloc( namedint_cell_t, 1 );
    zI2A( i, buf );
    zNameSet( &cp->data, buf );
    cp->data.val = i;
    zListInsertHead( &list, cp );
  }
  for( i=0; i<SIZE; i++ ){
    zI2A( ( val = zRandI( 0, SIZE-1 ) ), buf );
    zListFindName( &list, buf, &cp );
    if( atoi(buf) != val ) result1 = false;
  }
  zI2A( SIZE, buf );
  zListFindName( &list, buf, &cp );
  result2 = cp ? false : true;
  while( !zListIsEmpty( &list ) ){
    zListDeleteHead( &list, &cp );
    zNameFree( &cp->data );
    free( cp );
  }
  zAssert( zListFindName (successful case), result1 );
  zAssert( zListFindName (failure case), result2 );
}

bool test_purge_check(zIntList *list, int i)
{
  zIntListCell *cp;
  bool result = true;
  int k = 0;

  zListForEach( list, cp ){
    if( k < i ){
      if( cp->data != k ) result = false;
    } else{
      if( cp->data != k + 1 ) result = false;
    }
    k++;
  }
  return result;
}

void assert_purge(void)
{
  zIntList list;
  zIntListCell *cp;
  int i;
  bool result = true;

  for( i=0; i<SIZE; i++ ){
    gen_intlist( &list, 0, SIZE-1 );
    zListItem( &list, i, &cp );
    zListPurge( &list, cp );
    if( !test_purge_check( &list, i ) ) result = false;
    zFree( cp );
    zListDestroy( zIntListCell, &list );
  }
  zAssert( zListPurge, result );
}

bool test_swap_check(zIntList *list, int i, int j)
{
  int k = 0;
  zIntListCell *cp;
  bool result = true;

  zListForEach( list, cp ){
    if( k == i ){
      if( cp->data != j ) result = false;
    } else
    if( k == j ){
      if( cp->data != i ) result = false;
    } else{
      if( cp->data != k ) result = false;
    }
    k++;
  }
  return result;
}

void assert_swap(void)
{
  zIntList list;
  zIntListCell *c1, *c2;
  int i, j;
  bool result = true;

  gen_intlist( &list, 0, SIZE-1 );
  for( i=0; i<SIZE; i++ )
    for( j=0; j<SIZE; j++ ){
      zListItem( &list, i, &c1 );
      zListItem( &list, j, &c2 );
      zListCellSwap( zIntListCell, c1, c2 );
      if( !test_swap_check( &list, i, j ) ) result = false;
      zListCellSwap( zIntListCell, c1, c2 );
    }
  zListDestroy( zIntListCell, &list );
  zAssert( zListCellSwap, result );
}

bool check_splice_move(zIntList *borrower, zIntList *renter)
{
  int i = 0;
  zIntListCell *cp;
  bool result = true;

  if( !zListIsEmpty( renter ) ) return false;
  zListForEach( borrower, cp )
    if( cp->data != i++ ) result = false;
  return result;
}

bool check_unsplice(zIntList *borrower, zIntList *renter)
{
  int i = 0;
  zIntListCell *cp;
  bool result = true;

  zListForEach( borrower, cp )
    if( cp->data != i++ ) result = false;
  zListForEach( renter, cp )
    if( cp->data != i++ ) result = false;
  return result;
}

void assert_splice_and_move(void)
{
  zIntList list1, list2;
  bool result;

  gen_intlist( &list1, 0, 9 );
  gen_intlist( &list2,10,15 );
  zListSpliceAndMoveA( &list1, &list2 );
  result = check_splice_move( &list1, &list2 );
  zListDestroy( zIntListCell, &list1 );
  zListDestroy( zIntListCell, &list2 );
  zAssert( zListSpliceAndMoveA, result );

  gen_intlist( &list1, 0, 9 );
  gen_intlist( &list2,10,15 );
  zListSpliceAndMoveZ( &list2, &list1 );
  result = check_splice_move( &list2, &list1 );
  zListDestroy( zIntListCell, &list1 );
  zListDestroy( zIntListCell, &list2 );
  zAssert( zListSpliceAndMoveZ, result );
}

bool check_intlist(zIntList *list, int from, int to)
{
  zIntListCell *cp;
  int i = from;

  if( zListSize(list) != to - from + 1 ) return false;
  zListForEach( list, cp )
    if( cp->data != i++ ) return false;
  return i == to + 1 && zListHead(list)->next == zListRoot(list) && zListTail(list)->prev == zListRoot(list);
}

void assert_move(void)
{
  zIntList src, dest;
  bool result;

  gen_intlist( &src, 0, SIZE-1 );
  zListInit( &dest );
  zListMoveTo( &src, &dest );
  result = zListIsEmpty( &src ) && zListHead(&src) == zListRoot(&src) && zListTail(&src) == zListRoot(&src) &&
    check_intlist( &dest, 0, SIZE-1 );
  zAssert( zListMoveTo, result );
  zListDestroy( zIntListCell, &dest );

  zListInit( &src );
  zListInit( &dest );
  zListMoveTo( &src, &dest );
  result = zListIsEmpty( &dest ) && zListHead(&dest) == zListRoot(&dest) && zListTail(&dest) == zListRoot(&dest) &&
    zListIsEmpty( &src ) && zListHead(&src) == zListRoot(&src) && zListTail(&src) == zListRoot(&src);
  zIntListAdd( &dest, 1 ); /* the root of dest should not be bound with that of src */
  result = result && zListIsEmpty( &src ) && zListHead(&src) == zListRoot(&src) && check_intlist( &dest, 1, 1 );
  zAssert( zListMoveTo (empty source), result );
  zListDestroy( zIntListCell, &dest );
}

void assert_unsplice(void)
{
  zIntList list1, list2;
  bool result;

  gen_intlist( &list1, 0, 4 );
  gen_intlist( &list2, 5, 9 );
  zListSpliceA( &list1, &list2 );
  zListUnsplice( &list1, &list2 );
  result = check_unsplice( &list1, &list2 );
  zListDestroy( zIntListCell, &list1 );
  zListDestroy( zIntListCell, &list2 );
  zAssert( zListUnsplice (head case), result );

  gen_intlist( &list1, 0, 4 );
  gen_intlist( &list2, 5, 9 );
  zListSpliceZ( &list2, &list1 );
  zListUnsplice( &list2, &list1 );
  result = check_unsplice( &list1, &list2 );
  zListDestroy( zIntListCell, &list1 );
  zListDestroy( zIntListCell, &list2 );
  zAssert( zListUnsplice (tail case), result );
}

bool test_check_dup(zIntList *list1, zIntList *list2)
{
  zIntListCell *cp1, *cp2;

  for( cp1=zListTail(list1), cp2=zListTail(list2); cp1!=zListRoot(list1) && cp2!=zListRoot(list2); cp1=zListCellNext(cp1), cp2=zListCellNext(cp2) )
    if( cp1->data != cp2->data ) return false;
  return true;
}

void assert_dup(void)
{
  zIntList list1, list2;
  bool result;

  gen_intlist( &list1, 0, SIZE-1 );
  zListDup( zIntListCell, &list1, &list2 );
  result = test_check_dup( &list1, &list2 );
  zListDestroy( zIntListCell, &list1 );
  zListDestroy( zIntListCell, &list2 );
  zAssert( zListDup, result );
}

ZEDA_DEF_LIST_QUICKSORT( zIntList, zIntListCell );

int test_quicksort_cmp(zIntListCell *v1, zIntListCell *v2, void *dummy)
{
  if( v1->data == v2->data ) return 0;
  return ( v1->data > v2->data ) ? 1 : -1;
}

void assert_quicksort(void)
{
  int i, prev_val = 1 - INT_MAX;
  zIntList list;
  zIntListCell *cp;
  bool result = true;

  gen_intlist_rand( &list, SIZE, -100, 100 );
  zIntListQuickSort( &list, test_quicksort_cmp, NULL );
  for( i=0; !zListIsEmpty(&list); i++ ){
    zListDeleteTail( &list, &cp );
    if( cp->data < prev_val ) result = false;
    prev_val = cp->data;
    zFree( cp );
  }
  zAssert( zListDefineQuickSort (quicksort), result );
}

void assert_quickselect(void)
{
  zIntList list;
  zIntListCell *cp;
  const int size = 100;
  int i, prev_val = -20;
  bool result = true;

  zListInit( &list );
  for( i=0; i<size; i++ ){
    cp = zAlloc( zIntListCell, 1 );
    cp->data = zRandI( -20, 20 );
    zListInsertHead( &list, cp );
  }
  for( i=0; i<size; i++ ){
    cp = zIntListQuickSelect( &list, i, test_quicksort_cmp, NULL );
    if( cp->data < prev_val ) result = false;
    prev_val = cp->data;
  }
  zListDestroy( zIntListCell, &list );
  zAssert( zListDefineQuickSort (quickselect), result );
}

int test_quicksort_cmp_count(zIntListCell *v1, zIntListCell *v2, void *count)
{
  (*(long *)count)++;
  return test_quicksort_cmp( v1, v2, NULL );
}

/* partially sorted patterns which are unevenly split by a pivot at an end */
int gen_skewed_val(int i, int n, int pattern)
{
  switch( pattern ){
  case 0:  return i;                                   /* ascending */
  case 1:  return n - i;                               /* descending */
  case 2:  return abs( i - n/2 );                      /* V-shaped */
  case 3:  return n/2 - abs( i - n/2 );                /* inverted V-shaped */
  default: return i < n/2 ? 2*i : 2*(n-i)-1;           /* organ pipe */
  }
}

void assert_quicksort_skewed(void)
{
  const int n = 4096, log2n = 12, pattern_num = 5;
  zIntList list;
  zIntListCell *cp;
  int i, pattern, prev_val, median = 0;
  long count;
  bool result_sort = true, result_sort_count = true, result_select = true, result_select_count = true;

  for( pattern=0; pattern<pattern_num; pattern++ ){
    zListInit( &list );
    for( i=0; i<n; i++ ) zIntListAdd( &list, gen_skewed_val( i, n, pattern ) );
    count = 0;
    zIntListQuickSort( &list, test_quicksort_cmp_count, &count );
    /* O(n log n): the head pivot takes about n^2/2 comparisons for sorted lists. */
    if( count > 3 * n * log2n ) result_sort_count = false;
    i = 0; prev_val = -1;
    zListForEach( &list, cp ){
      if( cp->data < prev_val ) result_sort = false;
      if( i++ == n/2 ) median = cp->data;
      prev_val = cp->data;
    }
    zListDestroy( zIntListCell, &list );
    for( i=0; i<n; i++ ) zIntListAdd( &list, gen_skewed_val( i, n, pattern ) );
    count = 0;
    if( zIntListQuickSelect( &list, n/2, test_quicksort_cmp_count, &count )->data != median ) result_select = false;
    /* O(n) */
    if( count > 8 * n ) result_select_count = false;
    zListDestroy( zIntListCell, &list );
  }
  zAssert( zListDefineQuickSort (quicksort of skewed lists), result_sort );
  zAssert( zListDefineQuickSort (number of comparisons in quicksort of skewed lists), result_sort_count );
  zAssert( zListDefineQuickSort (quickselect of skewed lists), result_select );
  zAssert( zListDefineQuickSort (number of comparisons in quickselect of skewed lists), result_select_count );
}

/* a list class declared in advance and defined afterward */
ZEDA_DECL_LIST_CLASS( declared_list_t, declared_list_cell_t );

typedef struct{
  declared_list_cell_t *cell; /* refers to the cell class declared in advance */
} declared_list_ref_t;

ZEDA_DEF_DECLED_LIST_CLASS( declared_list_t, declared_list_cell_t, int );

void assert_declared_list(void)
{
  declared_list_t list;
  declared_list_cell_t cell[3], *cp;
  declared_list_ref_t ref;
  int i, sum = 0;

  zListInit( &list );
  for( i=0; i<3; i++ ){
    cell[i].data = i + 1;
    zListInsertHead( &list, &cell[i] );
  }
  ref.cell = zListTail( &list );
  zListForEach( &list, cp ) sum += cp->data;
  zAssert( ZEDA_DEF_DECLED_LIST_CLASS, zListSize(&list) == 3 && sum == 6 && ref.cell->data == 1 );
}

int main(void)
{
  zRandInit();
  assert_list_item();
  assert_list_name_find();
  assert_swap();
  assert_purge();
  assert_splice_and_move();
  assert_move();
  assert_unsplice();
  assert_dup();
  assert_quicksort();
  assert_quickselect();
  assert_quicksort_skewed();
  assert_declared_list();
  return EXIT_SUCCESS;
}
