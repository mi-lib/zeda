/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_list.h
 * \brief list operation.
 * \author Zhidao
 */

#ifndef __ZEDA_LIST_H__
#define __ZEDA_LIST_H__

#include <zeda/zeda_misc.h>

/* ********************************************************** */
/*! \defgroup list dynamically-allocated list
 * \{ *//* ************************************************** */

/*! \def ZEDA_DEF_LIST_CLASS( list_t, cell_t, data_t )
 * \brief define a looped bidirectional list class.
 *
 * A macro ZEDA_DEF_LIST_CLASS() simultaneously defines a new bidirectional list class and a list cell
 * class for it.
 *
 * The list cell class, which is named \a cell_t has pointers to the previous and the next cells, and
 * a data of a specified type \a data_t.
 *
 * The list class, which is named \a list_t, has a sentinel root cell of the type \a cell_t and the
 * number of cells that it has.
 * In C++, the list class cannot be copied, since the root cell is linked to itself in an empty list
 * and the cells are linked to the root. Use zListMoveTo() to move cells of a list to another.
 *
 * ZEDA_DECL_LIST_CLASS() declares the list class \a list_t and the list cell class \a cell_t in
 * advance, and ZEDA_DEF_DECLED_LIST_CLASS() defines them afterward. They have to be used as a pair
 * instead of ZEDA_DEF_LIST_CLASS(), since the type names cannot be typedef'ed twice in C before C11.
 */
#define ZEDA_DECL_LIST_CLASS(list_t,cell_t) \
  ZDECL_STRUCT( cell_t ); \
  ZDECL_STRUCT( list_t )

#ifdef __cplusplus
#define ZEDA_DEF_DECLED_LIST_CLASS(list_t,cell_t,data_t) \
struct cell_t{ \
  cell_t *prev, *next; \
  data_t data; \
  cell_t() : prev{this}, next{this} {} \
};\
struct list_t{ \
  int size; \
  cell_t root; \
 public: \
  list_t(){ zListInit( this ); } \
  list_t(const list_t &src) = delete; \
  list_t &operator=(const list_t &src) = delete; \
  cell_t *head(){ return zListHead( this ); } \
  cell_t *tail(){ return zListTail( this ); } \
  void init(){ zListInit( this ); } \
  bool isEmpty(){ return zListIsEmpty( this ); } \
  void insertHead(cell_t *cell){ zListInsertHead( this, cell ); } \
  void insertTail(cell_t *cell){ zListInsertTail( this, cell ); } \
  cell_t *deleteHead(){ \
    cell_t *cellptr; \
    zListDeleteHead( this, &cellptr ); \
    return cellptr; \
  } \
  cell_t *deleteTail(){ \
    cell_t *cellptr; \
    zListDeleteTail( this, &cellptr ); \
    return cellptr; \
  } \
  cell_t *purge(cell_t *cell){ zListPurge( this, cell ); return cell; } \
  void spliceA(list_t *renterlist){ zListSpliceA( this, renterlist ); } \
  void spliceZ(list_t *renterlist){ zListSpliceZ( this, renterlist ); } \
  void splicemoveA(list_t *renterlist){ zListSpliceAndMoveA( this, renterlist ); } \
  void splicemoveZ(list_t *renterlist){ zListSpliceAndMoveZ( this, renterlist ); } \
}
#else
#define ZEDA_DEF_DECLED_LIST_CLASS(list_t,cell_t,data_t) \
struct _##cell_t{ \
  cell_t *prev, *next; \
  data_t data; \
}; \
struct _##list_t{ \
  int size; \
  cell_t root; \
}
#endif /* __cplusplus */

#define ZEDA_DEF_LIST_CLASS(list_t,cell_t,data_t) \
  ZEDA_DECL_LIST_CLASS( list_t, cell_t ); \
  ZEDA_DEF_DECLED_LIST_CLASS( list_t, cell_t, data_t )

/*! \brief a pointer to the previous cell of \a cell. */
#define zListCellPrev(cell) (cell)->prev
/*! \brief a pointer to the next cell of \a cell. */
#define zListCellNext(cell) (cell)->next
/*! \brief set the previous cell of \a cell for \a prevcell. */
#define zListCellSetPrev(cell,prevcell) ( zListCellPrev(cell) = (prevcell) )
/*! \brief set the next cell of \a cell for \a nextcell. */
#define zListCellSetNext(cell,nextcell) ( zListCellNext(cell) = (nextcell) )

/*! \brief initialize a list cell \a cell. */
#define zListCellInit(cell) do{ \
  zListCellSetNext( cell, cell ); \
  zListCellSetPrev( cell, cell ); \
} while(0)

/*! \brief bind two list cells \a latter and \a former.
    \a latter is to be the latter cell, while \a fomer is to be the former cell. */
#define zListCellBind(latter,former) do{ \
  zListCellSetPrev( former, latter ); \
  zListCellSetNext( latter, former ); \
} while(0)

/*! \brief insert a list cell \a nextcell to the next of \a cell. */
#define zListCellInsertNext(cell,nextcell) do{ \
  zListCellBind( nextcell, zListCellNext(cell) ); \
  zListCellBind( cell, nextcell ); \
} while(0)

/*! \brief insert a list cell \a prevcell to the previous of \a cell. */
#define zListCellInsertPrev(cell,prevcell) do{ \
  zListCellBind( zListCellPrev(cell), prevcell ); \
  zListCellBind( prevcell, cell ); \
} while(0)

/*! \brief purge a cell \a cell from a list. */
#define zListCellPurge(cell) do{ \
  zListCellBind( zListCellPrev(cell), zListCellNext(cell) ); \
  zListCellInit( cell ); \
} while(0)

/*! \brief delete the next cell of \a cell from a list.
    The deleted cell is stored into \a nextcellptr. */
#define zListCellDeleteNext(cell,nextcellptr) do{ \
  if( zListCellNext(cell) != (cell) ){ \
    *(nextcellptr) = zListCellNext(cell); \
    zListCellPurge( *(nextcellptr) ); \
  } else \
    *(nextcellptr) = NULL; \
} while(0)

/*! \brief delete the previous cell of \a cell from a list.
    The deleted cell is stored into \a prevcellptr. */
#define zListCellDeletePrev(cell,prevcellptr) do{ \
  if( zListCellPrev(cell) != (cell) ){ \
    *(prevcellptr) = zListCellPrev(cell); \
    zListCellPurge( *(prevcellptr) ); \
  } else \
    *(prevcellptr) = NULL; \
} while(0)

/*! \brief swap the positions of two list cells \a cell1 and \a cell2.
    \a cell_t is the type of list cells. */
#define zListCellSwap(cell_t,cell1,cell2) do{ \
  cell_t *__zlist_cell_swap_tmp; \
  __zlist_cell_swap_tmp = zListCellPrev(cell1); \
  zListCellBind( zListCellPrev(cell2), cell1 ); \
  zListCellBind( __zlist_cell_swap_tmp, cell2 ); \
  __zlist_cell_swap_tmp = zListCellNext(cell1); \
  zListCellBind( cell1, zListCellNext(cell2) ); \
  zListCellBind( cell2, __zlist_cell_swap_tmp ); \
} while(0)

#ifndef __KERNEL__
/*! \brief print connections around a list cell \a cell to the file \a file. */
#define zListCellFPrint(fp,cell) do{ \
  fprintf( fp, "cell [%p] ", (void *)(cell) ); \
  fprintf( fp, "%p <- prev | next-> %p\n", (void *)zListCellPrev(cell), (void *)zListCellNext(cell) ); \
} while(0)
/*! \brief print pointing information of a list cell \a cell to the standard output. */
#define zListCellPrint(cell)  zListCellFPrint( stdout, cell )
#else
#define zListCellPrint(cell) do{ \
  printk( "cell [%p] ", cell ); \
  printk( "%p <- prev | next-> %p\n", zListCellPrev(cell), zListCellNext(cell) ); \
} while(0)
#endif /* __KERNEL__ */

/* ********************************************************** */
/* bidirectional ring list structure
 * ********************************************************** */

/*! \brief the size of a list \a list. */
#define zListSize(list)     (list)->size
/*! \brief the root cell of a list \a list. */
#define zListRoot(list)     ( &(list)->root )
/*! \brief the head cell (the previous of the root) of a list \a list. */
#define zListHead(list)     zListCellPrev( zListRoot(list) )
/*! \brief the tail cell (the next of the root) of a list \a list. */
#define zListTail(list)     zListCellNext( zListRoot(list) )

/*! \brief set the size of a list \a list for \a n (not recommended to use in user programs). */
#define zListSetSize(list,n) ( zListSize(list) = (n) )
/*! \brief increment the size of a list \a list (not recommended to use in user programs). */
#define zListIncSize(list)   ( zListSize(list)++ )
/*! \brief decrement the size of a list \a list (not recommended to use in user programs). */
#define zListDecSize(list)   ( zListSize(list)-- )

/*! \brief check if a list \a list is empty. */
#define zListIsEmpty(list)   ( zListSize(list) == 0 )

/*! \brief initialize a list \a list. */
#define zListInit(list) do{ \
  zListSetSize( list, 0 ); \
  zListCellInit( zListRoot(list) ); \
} while(0)

/*! \brief destroy a list \a list. \a cell_t is the type of list cells. */
#define zListDestroy(cell_t,list) do{ \
  cell_t *__zlist_destroy_cell = NULL; \
  while( !zListIsEmpty( list ) ){ \
    zListDeleteHead( list, &__zlist_destroy_cell ); \
    zFree( __zlist_destroy_cell ); \
  } \
} while(0)

/*! \brief insert a list cell \a nextcell to the next of \a cell in a list \a list. */
#define zListInsertNext(list,cell,nextcell) do{ \
  zListCellInsertNext( cell, nextcell ); \
  zListIncSize( list ); \
} while(0)

/*! \brief insert a list cell \a prevcell to the previous of \a cell in a list \a list. */
#define zListInsertPrev(list,cell,prevcell) do{ \
  zListCellInsertPrev( cell, prevcell ); \
  zListIncSize( list ); \
} while(0)

/*! \brief insert a list cell \a cell to the head of a list \a list. */
#define zListInsertHead(list,cell) zListInsertPrev( list, zListRoot(list), cell )
/*! \brief insert a list cell \a cell to the tail of a list \a list. */
#define zListInsertTail(list,cell) zListInsertNext( list, zListRoot(list), cell )

/*! \brief delete the next cell of \a cell of a list \a list.
    The deleted cell is stored into \a nextcellptr. */
#define zListDeleteNext(list,cell,nextcellptr) do{ \
  zListCellDeleteNext( cell, nextcellptr ); \
  zListDecSize( list ); \
} while(0)

/*! \brief delete the previous cell of \a cell of a list \a list.
    The deleted cell is stored into \a prevcellptr. */
#define zListDeletePrev(list,cell,prevcellptr) do{ \
  zListCellDeletePrev( cell, prevcellptr ); \
  zListDecSize( list ); \
} while(0)

/*! \brief delete the head cell of a list \a list.
    The deleted cell is stored into \a cellptr. */
#define zListDeleteHead(list,cellptr) zListDeletePrev( list, zListRoot(list), cellptr )
/*! \brief delete the tail cell of a list \a list.
    The deleted cell is stored into \a cellptr. */
#define zListDeleteTail(list,cellptr) zListDeleteNext( list, zListRoot(list), cellptr )

/*! \brief purge a list cell \a cell in a list \a list. */
#define zListPurge(list,cell) do{ \
  zListCellPurge( cell ); \
  zListDecSize( list ); \
} while(0)

/*! \brief splice a list \a renter to the head of another list \a borrower. */
#define zListSpliceA(borrower,renter) do{ \
  if( !zListIsEmpty( renter ) ){ \
    zListCellBind( zListHead(borrower), zListTail(renter) ); \
    zListCellBind( zListHead(renter), zListRoot(borrower) ); \
    zListSize(borrower) += zListSize(renter); \
  } \
} while(0)

/*! \brief aplice a list \a renter to the tail of another list \a borrower. */
#define zListSpliceZ(borrower,renter) do{ \
  if( !zListIsEmpty( renter ) ){ \
    zListCellBind( zListHead(renter), zListTail(borrower) ); \
    zListCellBind( zListRoot(borrower), zListTail(renter) ); \
    zListSize(borrower) += zListSize(renter); \
  } \
} while(0)

/*! \brief splice a list \a renter to the head of another list \a borrower, and move ownership of \a renter
 * to \a borrower. As the result, \a renter becomes empty. */
#define zListSpliceAndMoveA(borrower,renter) do{ \
  zListSpliceA( borrower, renter ); \
  if( !zListIsEmpty( renter ) ) zListInit( renter ); \
} while(0)

/*! \brief splice a list \a renter to the tail of another list \a borrower, and move ownership of \a renter
 * to \a borrower. As the result, \a renter becomes empty. */
#define zListSpliceAndMoveZ(borrower,renter) do{ \
  zListSpliceZ( borrower, renter ); \
  if( !zListIsEmpty( renter ) ) zListInit( renter ); \
} while(0)

/*! \brief unsplice a list \a renter from the head of another list \a borrower.
 * \a renter must be spliced to \a borrower by zListSpliceA and keep the ownership. Otherwise, it fails. */
#define zListUnsplice(borrower,renter) do{ \
  if( !zListIsEmpty( renter ) ){ \
    zListCellBind( zListCellPrev( zListTail(renter) ), zListCellNext( zListHead(renter) ) ); \
    zListCellBind( zListRoot(renter), zListTail(renter) ); \
    zListCellBind( zListHead(renter), zListRoot(renter) ); \
    zListSize(borrower) -= zListSize(renter); \
  } \
} while(0)

/*! \brief move a list to another. */
#define zListMoveTo(src,dest) do{ \
  if( zListIsEmpty( dest ) ){ \
    zListCellBind( zListRoot(dest), zListTail(src) ); \
    zListCellBind( zListHead(src), zListRoot(dest) ); \
    zListSetSize( dest, zListSize(src) ); \
    zListInit( src ); \
  } else{ \
    ZRUNERROR( ZEDA_ERR_LIST_NOT_EMPTY ); \
  } \
} while(0)

/*! \brief swap two lists \a list1 and \a list2. */
#define zListSwap(cell_t,list1,list2) do{ \
  int __tmpsize; \
  zListCellSwap( cell_t, zListRoot(list1), zListRoot(list2) ); \
  __tmpsize = zListSize(list1); \
  zListSetSize( list1, zListSize(list2) ); \
  zListSetSize( list2, __tmpsize ); \
} while(0)

/*! \brief duplicate a list \a src to \a dest. \a cell_t is the type of list cells. */
#define zListDup(cell_t,src,dest) do{ \
  cell_t *__zlist_scp, *__zlist_new_cell; \
  zListInit( dest ); \
  zListForEach( src, __zlist_scp ){ \
    if( !( __zlist_new_cell = zAlloc( cell_t, 1 ) ) ){ \
      ZALLOCERROR(); \
      break; \
    } \
    zCopy( cell_t, __zlist_scp, __zlist_new_cell ); \
    zListInsertHead( dest, __zlist_new_cell ); \
  } \
  if( zListSize( dest ) != zListSize( src ) ){ \
    zListDestroy( cell_t, dest ); \
  } \
} while(0)

/*! \brief succeed a process for each cell of a list \a list from the current \a cell to the head. */
#define zListToHead(list,cell) \
  for( ; (cell)!=zListRoot(list); (cell)=zListCellNext(cell) )
/*! \brief succeed a process for each cell of a list \a list from the current \a cell to the tail. */
#define zListToTail(list,cell) \
  for( ; (cell)!=zListRoot(list); (cell)=zListCellPrev(cell) )
/*! \brief succeed a process for each cell in a list \a list.
    Each cell is pointed by \a cell from the tail to the head. */
#define zListForEach(list,cell) \
  for( (cell)=zListTail(list); (cell)!=zListRoot(list); (cell)=zListCellNext(cell) )
/*! \brief succeed a process for each cell in a list \a list.
    Each cell is pointed by \a cell from the head back to the tail. */
#define zListForEachRew(list,cell) \
  for( (cell)=zListHead(list); (cell)!=zListRoot(list); (cell)=zListCellPrev(cell) )

/*! \def zListItem(list,i,cp)
    \brief refer the \a i th cell of a list \a list, and let \a cp point the cell. */
#define zListItem(list,i,cp) do{ \
  int __z_list_item_id; \
  int __z_list_item_tmp; \
  __z_list_item_id = (i); \
  *(cp) = NULL; \
  if( __z_list_item_id >= 0 && __z_list_item_id < zListSize(list) ){ \
    if( __z_list_item_id <= zListSize(list) - __z_list_item_id ){ \
      __z_list_item_tmp = 0; \
      zListForEach( list, *(cp) ) \
        if( __z_list_item_tmp++ == __z_list_item_id ) break; \
    } else{ \
      __z_list_item_tmp = zListSize( list ); \
      zListForEachRew( list, *(cp) ) \
        if( --__z_list_item_tmp == __z_list_item_id ) break; \
    } \
  } \
} while(0)

/*! \brief find a list cell of \a list by a name string \a _name. */
#define zListFindName(list,_name,cp) do{ \
  zListForEach( list, *(cp) ){ \
    if( strcmp( zName(&(*(cp))->data), _name ) == 0 ) break; \
  } \
  if( *(cp) == zListRoot(list) ) *(cp) = NULL; \
} while(0)

/*! \brief define the quick sort method for a list class.
 *
 * ZEDA_DEF_LIST_QUICKSORT() defines quicksort/quickselect/quickmedian functions for a given list class
 * \a list_t and a list cell class \a cell_t. \a list_t class must stand upon \a cell_t class.
 *
 * The functions to be defined have the following prototypes:
 *  \a cell_t *list_tQuickSelect(\a list_t *list, int order, int (* cmp)(void*,void*,void*), void *util);
 *  \a cell_t *list_tQuickMedian(\a list_t *list, int (* cmp)(void*,void*,void*), void *util);
 *  void list_tQuickSort(\a list_t *list, int (* cmp)(void*,void*,void*), void *util);
 *
 * The cells of \a list will be sorted in ascending order according to the comparison function \a cmp.
 * (The factor \a a in the \a list is put after another factor \a b if \a cmp(\a a,\a b,\a p) > 0.
 * \a p is for programmer's utility, given by \a util.)
 */
#define ZEDA_DEF_LIST_QUICKSELECT_PROTOTYPE(list_t, cell_t) \
cell_t *list_t##QuickSelect(list_t *list, int order, int (* cmp)(cell_t*,cell_t*,void*), void *util)
#define ZEDA_DEF_LIST_QUICKMEDIAN_PROTOTYPE(list_t, cell_t) \
cell_t *list_t##QuickMedian(list_t *list, int (* cmp)(cell_t*,cell_t*,void*), void *util)
#define ZEDA_DEF_LIST_QUICKSORT_PROTOTYPE(list_t, cell_t) \
void list_t##QuickSort(list_t *list, int (* cmp)(cell_t*,cell_t*,void*), void *util)

/* the minimum number of cells of a list to choose a pivot by Tukey's ninther in quicksort. */
#define ZEDA_LIST_QUICKSORT_NINTHER_MIN 40

#define ZEDA_DEF_LIST_QUICKSORT(list_t, cell_t) \
static cell_t *_##list_t##QuickMedian3(cell_t *c1, cell_t *c2, cell_t *c3, int (* cmp)(cell_t*,cell_t*,void*), void *util){ \
  if( cmp( c1, c2, util ) < 0 ){ \
    if( cmp( c2, c3, util ) < 0 ) return c2; \
    return cmp( c1, c3, util ) < 0 ? c3 : c1; \
  } \
  if( cmp( c2, c3, util ) > 0 ) return c2; \
  return cmp( c1, c3, util ) > 0 ? c3 : c1; \
} \
static cell_t *_##list_t##QuickPivot(list_t *list, int (* cmp)(cell_t*,cell_t*,void*), void *util){ \
  cell_t *cell[9], *cp; \
  int pos[9], n, m, s, i, j, k; \
  if( ( n = zListSize(list) ) < 3 ) return zListTail(list); \
  m = ( n - 1 ) / 2; \
  if( n < ZEDA_LIST_QUICKSORT_NINTHER_MIN ){ \
    pos[0] = 0; pos[1] = m; pos[2] = n - 1; k = 3; \
  } else{ \
    s = n / 8; \
    pos[0] = 0;       pos[1] = s;       pos[2] = 2*s; \
    pos[3] = m - s;   pos[4] = m;       pos[5] = m + s; \
    pos[6] = n-1-2*s; pos[7] = n-1-s;   pos[8] = n - 1; k = 9; \
  } \
  i = j = 0; \
  zListForEach( list, cp ){ \
    if( pos[j] == i ){ \
      cell[j] = cp; \
      if( ++j == k ) break; \
    } \
    i++; \
  } \
  if( k == 3 ) return _##list_t##QuickMedian3( cell[0], cell[1], cell[2], cmp, util ); \
  return _##list_t##QuickMedian3( \
    _##list_t##QuickMedian3( cell[0], cell[1], cell[2], cmp, util ), \
    _##list_t##QuickMedian3( cell[3], cell[4], cell[5], cmp, util ), \
    _##list_t##QuickMedian3( cell[6], cell[7], cell[8], cmp, util ), cmp, util ); \
} \
static void _##list_t##QuickPartition(list_t *src, list_t *list_small, list_t *list_equal, list_t *list_large, int (* cmp)(cell_t*,cell_t*,void*), void *util){ \
  cell_t *pivot, *cp; \
  int c; \
  if( zListIsEmpty( src ) ) return; \
  pivot = _##list_t##QuickPivot( src, cmp, util ); \
  while( !zListIsEmpty( src ) ){ \
    zListDeleteHead( src, &cp ); \
    if( ( c = cmp( cp, pivot, util ) ) < 0 ){ \
      zListInsertHead( list_small, cp ); \
    } else \
    if( c > 0 ){ \
      zListInsertHead( list_large, cp ); \
    } else{ \
      zListInsertHead( list_equal, cp ); \
    } \
  } \
} \
ZEDA_DEF_LIST_QUICKSELECT_PROTOTYPE(list_t, cell_t){ \
  list_t list_small, list_equal, list_large; \
  cell_t *result; \
  if( zListIsEmpty(list) ) return NULL; \
  if( zListSize(list) == 1 ) return zListHead(list); \
  zListInit( &list_small ); \
  zListInit( &list_equal ); \
  zListInit( &list_large ); \
  _##list_t##QuickPartition( list, &list_small, &list_equal, &list_large, cmp, util ); \
  if( order < zListSize(&list_small) ){ \
    result = list_t##QuickSelect( &list_small, order, cmp, util ); \
  } else if( order < zListSize(&list_small) + zListSize(&list_equal) ){ \
    result = zListTail(&list_equal); \
  } else { \
    result = list_t##QuickSelect( &list_large, order - zListSize(&list_small) - zListSize(&list_equal), cmp, util ); \
  } \
  zListSpliceAndMoveZ( list, &list_large ); \
  zListSpliceAndMoveZ( list, &list_equal ); \
  zListSpliceAndMoveZ( list, &list_small ); \
  return result; \
} \
ZEDA_DEF_LIST_QUICKMEDIAN_PROTOTYPE(list_t, cell_t){ \
  return list_t##QuickSelect( list, zListSize(list) / 2, cmp, util ); \
} \
ZEDA_DEF_LIST_QUICKSORT_PROTOTYPE(list_t, cell_t){ \
  list_t list_small, list_equal, list_large; \
  if( zListSize(list) <= 1 ) return; \
  zListInit( &list_small ); \
  zListInit( &list_equal ); \
  zListInit( &list_large ); \
  _##list_t##QuickPartition( list, &list_small, &list_equal, &list_large, cmp, util ); \
  list_t##QuickSort( &list_small, cmp, util ); \
  list_t##QuickSort( &list_large, cmp, util ); \
  zListSpliceAndMoveZ( list, &list_large ); \
  zListSpliceAndMoveZ( list, &list_equal ); \
  zListSpliceAndMoveZ( list, &list_small ); \
}

/* dummy list cell class */
ZEDA_DEF_LIST_CLASS(zList, zListCell, void*);

__BEGIN_DECLS

/*! \brief print connection information of a list.
 *
 * zListFPrint() prints the connection information of a list \a list to the current position of
 * a file \a fp with the following form.
 *
 *  number = X

 *  <0> cell [0xXXXXXXXXX]

 *      0xXXXXXXXXA <- prev | next -> 0xXXXXXXXXB

 *  <1> cell [0xXXXXXXXXB]

 *      0xXXXXXXXXX <- prev | next -> 0xXXXXXXXXC

 *   ...
 *
 * zListPrint() is also available to print the information to the standard output.
 * \sa
 * zListCellFPrint, zListCellPrint
 */
#ifndef __KERNEL__
__ZEDA_EXPORT void _zListFPrint(FILE *fp, zList *list);
#define zListFPrint(fp,list) _zListFPrint( fp, (zList *)(list) )
#define zListPrint(list)     zListFPrint( stdout, list )
#else
void zListPrint(zList *list);
#endif /* __KERNEL__ */

/* zStack/zQueue alias */

/*! \brief stack push operation. */
#define zStackPush(stack,cell) zListInsertHead(stack,cell)
/*! \brief stack pop operation. */
#define zStackPop(stack,cell)  zListDeleteHead(stack,cell)

/*! \brief pop the head cell of a stack, and push it to another. */
#define zStackMoveCell(cell_t,src,dest) do{ \
  cell_t *__z_list_stack_move_cp; \
  zStackPop( src, &__z_list_stack_move_cp ); \
  zStackPush( dest, __z_list_stack_move_cp ); \
} while(0)

/*! \brief enqueue operation. */
#define zQueueEnqueue(queue,cell) zListInsertTail(queue,cell)
/*! \brief dequeue operation. */
#define zQueueDequeue(queue,cell) zListDeleteHead(queue,cell)

/*! \brief dequeue the head cell of a queue, and enqueue it to another. */
#define zQueueMoveCell(cell_t,src,dest) do{ \
  cell_t *__z_list_queue_move_cp; \
  zQueueDequeue( src, &__z_list_queue_move_cp ); \
  zQueueEnqueue( dest, __z_list_queue_move_cp ); \
} while(0)

__END_DECLS

/*! \} */

/*! \struct zIntList
 * \brief a list of integer numbers.
 */
ZEDA_DEF_LIST_CLASS( zIntList, zIntListCell, int );

__BEGIN_DECLS

/*! \brief add an integer numer to a list. */
__ZEDA_EXPORT bool zIntListAdd(zIntList *list, int i);

#ifndef __KERNEL__
/*! \brief output a list of integer numbers. */
__ZEDA_EXPORT void zIntListFPrint(FILE *fp, zIntList *list);
#define zIntListPrint(list) zIntListFPrint( stdout, list )
#endif /* __KERNEL__ */

__END_DECLS

#endif /* __ZEDA_LIST_H__ */
