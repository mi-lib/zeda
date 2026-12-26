/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_array.h
 * \brief array operation.
 * \author Zhidao
 */

#ifndef __ZEDA_ARRAY_H__
#define __ZEDA_ARRAY_H__

#include <zeda/zeda_misc.h>
#include <zeda/zeda_name.h>

__BEGIN_DECLS

/* ********************************************************** */
/*! \defgroup array universal array operations.
 * \{ *//* ************************************************** */

/*! \brief mode of the buffer of an array.
 *
 * ZEDA_ARRAY_NONE: no buffer is assigned (initialized by zArrayInit(), zArray2Init() or zArrayNInit()).
 * ZEDA_ARRAY_ALLOCATED: the buffer is allocated by the array itself (zArrayAlloc(), zArrayClone(), etc.),
 * and is freed by zArrayFree(), zArray2Free() or zArrayNFree() (and the destructor in C++).
 * ZEDA_ARRAY_BORROWED: the buffer is borrowed from outside (zArrayAssign(), zArray2Assign(), zArrayNAssign(), etc.). It is
 * neither freed nor reallocated by the array. An operation which needs to reallocate it fails.
 */
typedef enum{
  ZEDA_ARRAY_NONE = 0,
  ZEDA_ARRAY_ALLOCATED,
  ZEDA_ARRAY_BORROWED,
} zArrayMode;

/*! \def ZEDA_DEF_ARRAY_CLASS(array_t,cell_t)
 * \brief generate array class.
 *
 * A macro ZEDA_DEF_ARRAY_CLASS() can generate a new array class, which
 * consists of the mode of the buffer (see zArrayMode), the size of the
 * array and the pointer to the array buffer.
 * \a array_t is the class name to be defined.
 * \a cell_t is the class name of the data to be arrayed.
 *
 * The size of the array is acquired by zArraySize().
 * The array head can be accessed by zArrayBuf().
 * Each element can be accessed by zArrayElem().
 * For a faster access to each element, zArrayElemNC() is also
 * available, which does not check the specified location.
 *
 * The array can be freed by calling zArrayFree().
 *
 * In C++, the array is allocated by the constructor array_t(int _capacity),
 * borrows a buffer by the constructor array_t(int _size, cell_t *_buf),
 * and is freed by the destructor only if it is allocated by itself.
 * The copy constructor and the copy assignment are not available.
 *
 * zArraySetElem() is available in order to set each element, which
 * works only if the specified location is valid. zArraySetElemNC()
 * is also available, which provides a faster access to each
 * element without checking the validity of specified location.
 * For frequent accesses to the head, neck (one-cell-before-head)
 * and tail, zArrayHead(), zArrayNeck() and zArrayTail() are
 * available.
 */
#ifdef __cplusplus
#define ZEDA_DEF_ARRAY_CLASS(array_t,cell_t) \
struct array_t{ \
  zArrayMode mode; \
  int capacity; \
  int size; \
  cell_t *buf; \
  array_t() : mode{ZEDA_ARRAY_NONE}, capacity{0}, size{0}, buf{NULL} {} \
  array_t(int _capacity){ zArrayAlloc( this, cell_t, _capacity ); } \
  array_t(int _size, cell_t *_buf){ zArrayAssign( this, _size, _buf ); } \
  array_t(const array_t &) = delete; \
  array_t &operator=(const array_t &) = delete; \
  ~array_t(){ zArrayFree( this ); } \
  int elemSize(){ return zArrayElemSize( this ); } \
  void resetSize(){ zArrayResetSize( this ); } \
  bool resize(int _size){ zArrayResize( this, _size ); return zArraySize(this) == _size; } \
  bool posIsValid(int pos){ return zArrayPosIsValid( this, pos ); } \
  cell_t *get(int i){ return zArrayElem( this, i ); } \
  cell_t *set(int i, const cell_t *data){ return (cell_t *)zArraySetElem( this, i, data ); } \
  cell_t *head() const { return zArrayHead( this ); } \
  cell_t *neck() const { return zArrayNeck( this ); } \
  cell_t *tail() const { return zArrayTail( this ); } \
  cell_t *operator[](int i){ return get( i ); } \
  void assign(int _capacity, cell_t *_buf){ zArrayAssign( this, _capacity, _buf ); } \
  array_t *init(){ zArrayInit( this ); return this; } \
  array_t *alloc(int _capacity){ \
    zArrayAlloc( this, cell_t, _capacity ); \
    return this->capacity == 0 ? NULL : this; \
  } \
  array_t *clone(array_t *dest) const { \
    zArrayClone( cell_t, this, dest ); \
    return dest->capacity == 0 ? NULL : dest; \
  } \
  array_t *clone(array_t &dest) const { return this->clone( &dest ); } \
  void _free(){ zArrayFree( this ); } \
  void moveto(array_t *dest){ zArrayMoveTo( this, dest ); } \
  void moveto(array_t &dest){ zArrayMoveTo( this, &dest ); } \
  cell_t *add(cell_t *data){ \
    int prev_size = this->size; \
    zArrayAdd( this, cell_t, data ); \
    return this->size == prev_size + 1 ? zArrayHead(this) : NULL; \
  } \
  cell_t *insert(int pos, cell_t *data){ \
    int prev_size = this->size; \
    zArrayInsert( this, cell_t, pos, data ); \
    return this->size == prev_size + 1 ? zArrayElemNC(this,pos) : NULL; \
  } \
  bool expand(int _size){ zArrayExpand( this, cell_t, _size ); return zArraySize(this) == _size; } \
  void _delete(int pos){ \
    zArrayDelete( this, cell_t, pos ); \
  } \
  bool append(array_t *subarray){ \
    int prev_capacity = this->capacity; \
    zArrayAppend( this, subarray, cell_t ); \
    return this->capacity == prev_capacity + zArrayCapacity(subarray); \
  } \
  bool append(array_t &subarray){ return this->append( &subarray ); } \
  void sort(int (* cmp)(void*,void*,void*), void *util){ zArrayQuickSort( this, cmp, util ); } \
  void insertsort(cell_t *memb, int (* cmp)(void*,void*,void*), void *util){ zArrayInsertSort( this, memb, cmp, util ); } \
  cell_t *select(int order, int (* cmp)(void*,void*,void*), void *util){ return (cell_t*)zArraySelect( this, order, cmp, util ); } \
  cell_t *median(int (* cmp)(void*,void*,void*), void *util){ return (cell_t*)zArrayMedian( this, cmp, util ); } \
}
#else
#define ZEDA_DEF_ARRAY_CLASS(array_t,cell_t) \
typedef struct{ \
  zArrayMode mode; \
  int capacity; \
  int size; \
  cell_t *buf; \
} array_t
#endif /* __cplusplus */

#define zArrayCapacity(array)      (array)->capacity
#define zArrayIsAllocated(array)   ( (array)->mode == ZEDA_ARRAY_ALLOCATED )
#define zArrayIsBorrowed(array)    ( (array)->mode == ZEDA_ARRAY_BORROWED )
#define zArraySize(array)          (array)->size
#define zArrayBuf(array)           (array)->buf

#define zArraySetSize(array,size)  ( zArraySize(array) = (size) )
#define zArrayResetSize(array)     zArraySetSize( array, zArrayCapacity(array) )

#define zArraySetBuf(array,buf)    ( zArrayBuf(array) = (buf) )

/*! \brief resize an array.
 * zArrayResize() resizes an array \a array to \a size if it is not larger than its capacity.
 */
#define zArrayResize(array,size) do{ \
  int __zarray_resize_size; \
  __zarray_resize_size = (size); \
  if( __zarray_resize_size >= 0 && __zarray_resize_size <= zArrayCapacity(array) ){ \
    zArraySetSize( array, __zarray_resize_size ); \
  } else{ \
    ZRUNERROR( ZEDA_ERR_ARRAY_UNABLETORESIZE, __zarray_resize_size, zArrayCapacity(array) ); \
  } \
} while(0)

/*! \brief check if specified position is valid for an array. */
#define zArrayPosIsValid(array,p)  ( (p) < zArraySize(array) && (p) >= 0 )

/* NOTE: do not use the following macro before allocating buffer */
#define zArrayElemSize(array)      ( zArrayBuf(array) ? sizeof(*zArrayBuf(array)) : 0 )

#define zArrayElemNC(array,i)      ( &zArrayBuf(array)[i] )
#define zArrayElem(array,i)        ( zArrayPosIsValid(array,i) ? zArrayElemNC(array,i) : NULL )
#define zArraySetElemNC(array,i,d) memcpy( (void *)zArrayElemNC(array,i), (void *)(d), zArrayElemSize(array) )
#define zArraySetElem(array,i,d)   ( zArrayPosIsValid(array,i) ? zArraySetElemNC(array,i,d) : NULL )

#define zArrayHead(array)          zArrayElemNC( array, zArraySize(array)-1 )
#define zArrayNeck(array)          zArrayElemNC( array, zArraySize(array)-2 )
#define zArrayTail(array)          zArrayElemNC( array, 0 )

/*! \brief assign a buffer and its size to an array. */
#define zArrayAssign(array,capacity,buf) do{ \
  zArraySetSize( array, ( zArrayCapacity(array) = (capacity) ) ); \
  zArraySetBuf( array, buf ); \
  (array)->mode = ZEDA_ARRAY_BORROWED; \
} while(0)

/*! \brief initialize an array. */
#define zArrayInit(array) do{ \
  zArraySetSize( array, ( zArrayCapacity(array) = 0 ) ); \
  zArraySetBuf( array, NULL ); \
  (array)->mode = ZEDA_ARRAY_NONE; \
} while(0)

/*! \brief allocate an array.
 * \param arrary array class instance to be allocated.
 * \param type the data type of the array cells.
 * \param capacity the maximum number of cells.
 */
#define zArrayAlloc(array,type,capacity) do{ \
  int __zarray_alloc_capacity; \
  if( ( __zarray_alloc_capacity = (capacity) ) <= 0 ) \
    zArrayInit( array ); \
  else{ \
    if( !( zArraySetBuf( array, zAlloc( type, __zarray_alloc_capacity ) ) ) ){ \
      ZALLOCERROR(); \
      zArrayInit( array ); \
    } else{ \
      zArraySetSize( array, ( zArrayCapacity(array) = __zarray_alloc_capacity ) ); \
      (array)->mode = ZEDA_ARRAY_ALLOCATED; \
    } \
  } \
} while(0)

/*! \brief clone an array.
 * zArrayClone() clones an array \a src to another array \a dest.
 */
#define zArrayClone(type,src,dest) do{ \
  zArrayInit( dest ); \
  if( ( zArraySetBuf( dest, (type *)zCloneMem( zArrayBuf(src), sizeof(type)*zArrayCapacity(src) ) ) ) ){ \
    zArrayCapacity(dest) = zArrayCapacity(src); \
    zArraySetSize( dest, zArraySize(src) ); \
    (dest)->mode = ZEDA_ARRAY_ALLOCATED; \
  } else{ \
    ZALLOCERROR(); \
  } \
} while(0)

/*! \brief free an array.
 * \param arr a pointer to the array to be freed.
 */
#define zArrayFree(array) do{\
  if( zArrayIsAllocated(array) ) _zFree( zArrayBuf(array) ); \
  zArrayInit( array ); \
} while(0)

/*! \brief move an array to another.
 *
 * zArrayMoveTo() moves an array pointed by \a src to another \a dest.
 * As the result, \a src will be emptied.
 * If \a dest is not empty, it is freed in advance.
 */
#define zArrayMoveTo(src,dest) do{ \
  zArrayFree( dest ); \
  zArrayCapacity(dest) = zArrayCapacity(src); \
  zArraySetSize( dest, zArraySize(src) ); \
  zArraySetBuf( dest, zArrayBuf(src) ); \
  (dest)->mode = (src)->mode; \
  zArrayInit(src); \
} while(0)

/*! zArrayFindName() is valid for an array of a named class.
 * \sa zNameFind.
 */
#define zArrayFindName(array,name,ptr) \
  zNameFind( zArrayBuf(array), zArraySize(array), name, ptr )

/*! \brief reallocate buffer of an array.
 *
 * zArrayRealloc() reallocate buffer of an array \a array. \a type if the type of cells of the array.
 * \a capacity of the new capacity of the array. if \a capacity is the same with the current
 * capacity of \a array, nothing happens. The size of \a array is remained even after the reallocation.
 */
#define zArrayRealloc(array,type,capacity) do{ \
  int __zarray_realloc_capacity; \
  type *__zarray_realloc_ap; \
  if( ( __zarray_realloc_capacity = (capacity) ) != zArrayCapacity(array) ){ \
    if( zArrayIsBorrowed(array) ){ \
      ZRUNERROR( ZEDA_ERR_ARRAY_BORROWED ); \
    } else \
    if( ( __zarray_realloc_ap = zRealloc( zArrayBuf(array), type, __zarray_realloc_capacity ) ) == NULL ){ \
      ZALLOCERROR(); \
    } else{ \
      zArraySetBuf( array, __zarray_realloc_ap ); \
      zArrayCapacity(array) = __zarray_realloc_capacity; \
      (array)->mode = ZEDA_ARRAY_ALLOCATED; \
    } \
  } \
} while(0)

/*! \brief the minimum capacity of an array allocated by zArrayExpand(). */
#define ZEDA_ARRAY_CHUNK_MIN 16

/*! \brief expand an array.
 *
 * zArrayExpand() sets the size of an array \a array to \a size.
 * \a type is the data type of the cells.
 * If \a size is not larger than the capacity of \a array, only the size is changed.
 * Otherwise, the buffer is reallocated with a capacity that is geometrically enlarged,
 * namely, the current capacity (or ZEDA_ARRAY_CHUNK_MIN if it is zero) is doubled until it gets not
 * smaller than \a size. Hence, a sequence of expansions by one cell is done with
 * an amortized constant cost.
 * The cells added newly are not initialized.
 *
 * Whether it succeeds can be checked by zArraySize(array) == size. On failure, the
 * size, the capacity and the buffer of \a array are unchanged.
 * \note
 * After the expansion, the capacity of \a array may be larger than its size.
 * zArrayResetSize() should not be applied to such an array, since it sets the size
 * to the capacity, which includes cells not initialized.
 */
#define zArrayExpand(array,type,size) do{ \
  int __zarray_expand_size; \
  int __zarray_expand_capacity; \
  type *__zarray_expand_ap; \
  if( ( __zarray_expand_size = (size) ) < 0 ){ \
    ZRUNERROR( ZEDA_ERR_ARRAY_UNABLETORESIZE, __zarray_expand_size, zArrayCapacity(array) ); \
  } else \
  if( __zarray_expand_size <= zArrayCapacity(array) ){ \
    zArraySetSize( array, __zarray_expand_size ); \
  } else \
  if( zArrayIsBorrowed(array) ){ \
    ZRUNERROR( ZEDA_ERR_ARRAY_BORROWED ); \
  } else{ \
    for( __zarray_expand_capacity = zArrayCapacity(array) > 0 ? zArrayCapacity(array) : ZEDA_ARRAY_CHUNK_MIN; \
         __zarray_expand_capacity < __zarray_expand_size; __zarray_expand_capacity *= 2 ) \
      if( __zarray_expand_capacity > INT_MAX / 2 ){ \
        __zarray_expand_capacity = __zarray_expand_size; \
        break; \
      } \
    if( (size_t)__zarray_expand_capacity > ( (size_t)-1 ) / sizeof(type) || \
        !( __zarray_expand_ap = zRealloc( zArrayBuf(array), type, __zarray_expand_capacity ) ) ){ \
      ZALLOCERROR(); \
    } else{ \
      zArraySetBuf( array, __zarray_expand_ap ); \
      zArrayCapacity(array) = __zarray_expand_capacity; \
      zArraySetSize( array, __zarray_expand_size ); \
      (array)->mode = ZEDA_ARRAY_ALLOCATED; \
    } \
  } \
} while(0)

/*! \brief add a new cell to an array.
 *
 * zArrayAdd() adds a new cell to an array \a array at the last, and copies data pointed by \a dat.
 * If the array is already occupied, the buffer with the incremented size is automatically reallocated.
 * \a type is the data type of the cell.
 */
#define zArrayAdd(array,type,dat) do{ \
  if( zArraySize(array) == zArrayCapacity(array) ) \
    zArrayRealloc( array, type, zArrayCapacity(array)+1 ); \
  if( zArraySize(array) < zArrayCapacity(array) ){ \
    zArraySetElemNC( array, zArraySize(array), dat ); \
    zArraySize(array)++; \
  } \
} while(0)

/*! \brief insert a new cell into an array.
 *
 * zArrayInsert() inserts a new cell pointed by \a dat to in an array \a array at the location specified
 * by \a pos, incrementing the size of \a array.
 * \a type is the data type of the cell.
 */
#define zArrayInsert(array,type,pos,dat) do{ \
  int __zarray_insert_pos; \
  __zarray_insert_pos = (pos); \
  if( __zarray_insert_pos > zArraySize(array) || __zarray_insert_pos < 0 ){ \
    ZRUNWARN( "invalid position %d/%d in array specified", __zarray_insert_pos, zArraySize(array) ); \
  } else{ \
    if( zArraySize(array) == zArrayCapacity(array) ) \
      zArrayRealloc( array, type, zArrayCapacity(array) + 1 ); \
    if( zArraySize(array) < zArrayCapacity(array) ){ \
      if( __zarray_insert_pos < zArraySize(array) ) \
        memmove( (void *)zArrayElemNC(array,__zarray_insert_pos+1), (void *)zArrayElemNC(array,__zarray_insert_pos), sizeof(type)*(zArraySize(array)-__zarray_insert_pos) ); \
      zArraySetElemNC( array, __zarray_insert_pos, dat ); \
      zArraySize(array)++; \
    } \
  } \
} while(0)

/*! \brief delete a cell from an array.
 *
 * zArrayDelete() deletes a cell at the location specified by \a pos in an array \a array, and decrement
 * the size of \a array.
 * \a type is the data type of the cell.
 */
#define zArrayDelete(array,type,pos) do{ \
  int __zarray_delete_pos; \
  __zarray_delete_pos = (pos); \
  if( zArrayPosIsValid( array, __zarray_delete_pos ) ){ \
    if( __zarray_delete_pos < zArraySize(array)-1 ) \
      memmove( (void *)zArrayElemNC(array,__zarray_delete_pos), (void *)zArrayElemNC(array,__zarray_delete_pos+1), sizeof(type)*(zArraySize(array)-__zarray_delete_pos-1) ); \
    zArraySize(array)--; \
  } else{ \
    ZRUNWARN( "invalid position %d/%d in array specified", __zarray_delete_pos, zArraySize(array)-1 );\
  }\
} while(0)

/*! \brief append an array to another.
 *
 * zArrayAppend() appends an array pointed by \a subarray to another array pointed by \a array.
 * \a type is the data type of the cell.
 */
#define zArrayAppend(array,subarray,type) do{ \
  if( zArrayIsBorrowed(array) ){ \
    ZRUNERROR( ZEDA_ERR_ARRAY_BORROWED ); \
  } else \
  if( zArrayCapacity(subarray) > 0 ){ \
    zArrayRealloc( array, type, zArrayCapacity(array) + zArrayCapacity(subarray) ); \
    if( zArraySize(array) < zArrayCapacity(array) ){ \
      memcpy( (void *)zArrayElemNC(array,zArraySize(array)), (void *)zArrayBuf(subarray), zArraySize(subarray)*sizeof(type) ); \
      zArraySize(array) += zArraySize(subarray); \
    } \
  } \
} while(0)

/*! \brief partition an array of pointers.
 *
 * zQuickPartition() partitions an array pointed by \a array based on the \a pivot_id th element of
 * \a array as a pivot. \a nmemb is the number of components of \a array, and \a size is the size of
 * an individual component.
 * The components of \a array are partitioned according to the comparison function \a cmp, namely,
 * all elements that make cmp(a,b,util) > 0 are put in the former half.
 * \a util is for programmer's utility.
 * \return
 * zQuickPartition() returns the index of the head of the latter-half partition of \a array.
 */
__ZEDA_EXPORT int zQuickPartition(void *array, int nmemb, int size, int (* cmp)(void*,void*,void*), void *util, int pivot_id);

/*! \brief quick sort for a pointer array.
 *
 * zQuickSort() sorts an array pointed by \a array by the quick sort algorithm.
 * \a nmemb is the number of components of \a array, and \a size is the size of an individual component.
 * The components of \a array are sorted in ascending order according to the comparison function \a cmp,
 * namely, a factor 'a' in the \a array is put after another factor 'b' if cmp(a,b,util) > 0, where
 * \a util is for programmer's utility.
 * \return
 * zQuickSort() returns no value.
 */
__ZEDA_EXPORT void zQuickSort(void *array, int nmemb, int size, int (*cmp)(void*,void*,void*), void *util);

/*! \brief quick sort for an array.
 *
 * zArrayQuickSort() is a macro which is a wrapper of zQuickSort() that sorts
 * an array pointed by \a array based on the quick sort algorithm. \a cmp and
 * \a util have the same roles with those for zQuickSort().
 * \sa
 * zQuickSort()
 */
#define zArrayQuickSort(arr,cmp,util) zQuickSort( (void*)zArrayBuf(arr), zArraySize(arr), zArrayElemSize(arr), cmp, util )

/*! \brief insert a member into a pointer array at sorted position.
 *
 * zInsertSort() inserts a new member \a memb into an array pointed by \a array in a sorted way.
 * \a nmemb is the number of components of \a array, and \a size is the size of an individual component.
 * It supposes that the array is occupied up to the \a i -1 th component.
 * 
 * The components of \a array will be sorted in ascending order according to the comparison function \a cmp.
 * Namely, a data 'a' in the \a array is put after another data 'b' if cmp(a,b,util) > 0, where \a util is
 * for programmer's utility.
 * \return
 * zInsertSort() returns a pointer \a memb if it succeeds. If \a i is larger than or equal to \a size,
 * it returns the null pointer.
 */
__ZEDA_EXPORT void *zInsertSort(void *array, void *memb, int i, int nmemb, int size, int (* cmp)(void*,void*,void*), void *util);

/*! \brief insert a member into an array at sorted position.
 *
 * zArrayInsertSort() is a macro that inserts a new member \a memb into an array pointed by \a array
 * in a sorted way. \a cmp and \a util have the same roles with those for zInsertSort().
 * \note
 * zArrayInsertSort() is a wrapper of zInsertSort().
 * \sa
 * zInsertSort()
 */
#define zArrayInsertSort(array,memb,cmp,util) do{ \
  if( zInsertSort( (void*)zArrayBuf(array), (memb), zArraySize(array), zArrayCapacity(array), zArrayElemSize(array), cmp, util ) ) \
    zArraySize(array)++; \
} while(0)

/*! \brief select an element of an array.
 *
 * zQuickSelect() selects the \a order th element of an array \a array.
 * \a nmemb is the number of the array.
 * \a size is the size of an element of the array.
 * \a cmp is a comparator function, which accepts a user-defined utility data \a util.
 * \note
 * The order of \a array is modified in this process.
 * \return
 * zQuickSelect() returns the pointer to the selected element.
 */
__ZEDA_EXPORT void *zQuickSelect(void *array, int nmemb, int size, int order, int (* cmp)(void*,void*,void*), void *util);

/*! \brief median of an array.
 *
 * zQuickMedian() selects the median, namely, the \a nmemb /2 th element of an array \a array.
 * The arguments are the same with those of zQuickSelect().
 * \note
 * The order of \a array is modified in this process.
 * \return
 * zQuickMedian() returns the pointer to the selected element.
 */
__ZEDA_EXPORT void *zQuickMedian(void *array, int nmemb, int size, int (* cmp)(void*,void*,void*), void *util);

/*! \brief select an element of an array. */
#define zArraySelect(array,order,cmp,util)      zQuickSelect( (void*)zArrayBuf(array), zArraySize(array), zArrayElemSize(array), order, cmp, util )

/*! \brief select the median of an array. */
#define zArrayMedian(array,cmp,util)            zArraySelect( array, zArraySize(array)/2, cmp, util )

/*! \} */

/* ********************************************************** */
/*! \defgroup array2 universal two-dimensional array operations.
 * \{ *//* ************************************************** */

/*! \def ZEDA_DEF_ARRAY2_CLASS(array_t,cell_t)
 * \brief generate two-dimensional array class.
 *
 * A macro ZEDA_DEF_ARRAY2_CLASS() can generate a new two-dimensional array
 * class, which consists of the row and column sizes of the array
 * and the pointer to the array buffer.
 * \a array_t is the class name to be defined.
 * \a cell_t is the class name of the data to be arrayed.
 *
 * The row and column sizes of the array are acquired by zArray2Size().
 * zArray2RowSize() and zArray2ColSize() are also available.
 * Each element can be accessed by zArray2Elem().
 * For a faster access to each element, zArray2ElemNC() is also
 * available, which does not check the specified location.
 *
 * The array can be freed by calling zArray2Free().
 *
 * zArray2SetElem() is available in order to set each element, which
 * works only if the specified location is valid. zArray2SetElemNC()
 * is also available, which provides a faster access to each element
 * without checking the validity of specified location.
 */
#ifdef __cplusplus
#define ZEDA_DEF_ARRAY2_CLASS(array_t,cell_t) \
struct array_t{ \
  zArrayMode mode; \
  int capacity[2]; \
  int size[2]; \
  cell_t *buf; \
  array_t *init(){ zArray2Init( this ); return this; } \
  array_t *alloc(int _rowsize, int _colsize){ \
    zArray2Alloc( this, cell_t, _rowsize, _colsize ); \
    return this->size[0] == _rowsize && this->size[1] == _colsize ? this : NULL; \
  } \
  array_t *clone(array_t *dest) const { \
    zArray2Clone( cell_t, this, dest ); \
    return dest->size[0] == this->size[0] && dest->size[1] == this->size[1] ? dest : NULL; \
  } \
  void _free(){ zArray2Free( this ); } \
  array_t() : mode{ZEDA_ARRAY_NONE}, capacity{ 0, 0 }, size{ 0, 0 }, buf{NULL} {} \
  array_t(int _rowsize, int _colsize){ zArray2Alloc( this, cell_t, _rowsize, _colsize ); } \
  array_t(int _rowsize, int _colsize, cell_t *_buf){ zArray2Assign( this, _rowsize, _colsize, _buf ); } \
  array_t(const array_t &) = delete; \
  array_t &operator=(const array_t &) = delete; \
  ~array_t(){ zArray2Free( this ); } \
  int elemSize(){ return zArray2ElemSize( this ); } \
  int rowcapacity(){ return zArray2RowCapacity( this ); } \
  int colcapacity(){ return zArray2ColCapacity( this ); } \
  int rowsize(){ return zArray2RowSize( this ); } \
  int colsize(){ return zArray2ColSize( this ); } \
  void resetRowSize(){ zArray2ResetRowSize( this ); } \
  void resetColSize(){ zArray2ResetColSize( this ); } \
  void resetSize(){ zArray2ResetSize( this ); } \
  bool rowResize(int _size){ zArray2RowResize( this, _size ); return zArray2RowSize(this) == _size; } \
  bool colResize(int _size){ zArray2ColResize( this, _size ); return zArray2ColSize(this) == _size; } \
  bool resize(int _rowsize, int _colsize){ zArray2Resize( this, _rowsize, _colsize ); return zArray2RowSize(this) == _rowsize && zArray2ColSize(this) == _colsize; } \
  bool posIsValid(int row, int col){ return zArray2PosIsValid( this, row, col ); } \
  cell_t *getNC(int i, int j){ return zArray2ElemNC( this, i, j ); } \
  cell_t *get(int i, int j){ return zArray2Elem( this, i, j ); } \
  cell_t *operator[](int i){ return zArray2RowBuf( this, i ); } \
  void setNC(int i, int j, const cell_t *elem){ zArray2SetElemNC( this, i, j, elem ); } \
  bool set(int i, int j, const cell_t *elem){ return zArray2SetElem( this, i, j, elem ) ? true : false; } \
}
#else
#define ZEDA_DEF_ARRAY2_CLASS(array_t,cell_t) \
typedef struct{ \
  zArrayMode mode; \
  int capacity[2]; \
  int size[2]; \
  cell_t *buf; \
} array_t
#endif /* __cplusplus */

#define zArray2Capacity(array,i)  (array)->capacity[(i)]
#define zArray2RowCapacity(array) (array)->capacity[0]
#define zArray2ColCapacity(array) (array)->capacity[1]
#define zArray2Size(array,i)      (array)->size[(i)]
#define zArray2RowSize(array)     (array)->size[0]
#define zArray2ColSize(array)     (array)->size[1]
#define zArray2Buf(array)         ( (array)->buf )
#define zArray2IsAllocated(array) ( (array)->mode == ZEDA_ARRAY_ALLOCATED )
#define zArray2IsBorrowed(array)  ( (array)->mode == ZEDA_ARRAY_BORROWED )
#define zArray2RowBufNC(array,i)  ( &zArray2Buf(array)[(i)*zArray2ColCapacity(array)] )
#define zArray2RowBuf(array,i)    ( (i) < zArray2RowSize(array) ? zArray2RowBufNC(array,i) : NULL )

#define zArray2SetRowSize(array,size) ( zArray2RowSize(array) = (size) )
#define zArray2SetColSize(array,size) ( zArray2ColSize(array) = (size) )
#define zArray2ResetRowSize(array)    zArray2SetRowSize( array, zArray2RowCapacity(array) )
#define zArray2ResetColSize(array)    zArray2SetColSize( array, zArray2ColCapacity(array) )
#define zArray2ResetSize(array) do{ \
  zArray2ResetRowSize( array ); \
  zArray2ResetColSize( array ); \
} while(0)

#define zArray2SetBuf(array,buf)   ( zArray2Buf(array) = (buf) )

/*! \brief resize row of a two-dimensional array. */
#define zArray2RowResize(array,size) do{ \
  int __zarray2_rowresize_size; \
  __zarray2_rowresize_size = (size); \
  if( __zarray2_rowresize_size >= 0 && __zarray2_rowresize_size <= zArray2RowCapacity(array) ){ \
    zArray2SetRowSize( array, __zarray2_rowresize_size ); \
  } else{ \
    ZRUNERROR( ZEDA_ERR_ARRAY2_UNABLETORESIZE, __zarray2_rowresize_size, zArray2ColSize(array), zArray2RowCapacity(array), zArray2ColCapacity(array) ); \
  } \
} while(0)

/*! \brief resize column of a two-dimensional array. */
#define zArray2ColResize(array,size) do{ \
  int __zarray2_colresize_size; \
  __zarray2_colresize_size = (size); \
  if( __zarray2_colresize_size >= 0 && __zarray2_colresize_size <= zArray2ColCapacity(array) ){ \
    zArray2SetColSize( array, __zarray2_colresize_size ); \
  } else{ \
    ZRUNERROR( ZEDA_ERR_ARRAY2_UNABLETORESIZE, zArray2RowSize(array), __zarray2_colresize_size, zArray2RowCapacity(array), zArray2ColCapacity(array) ); \
  } \
} while(0)

/*! \brief resize a two-dimensional array. */
#define zArray2Resize(array,rowsize,colsize) do{ \
  int __zarray2_resize_rowsize, __zarray2_resize_colsize; \
  __zarray2_resize_rowsize = (rowsize); \
  __zarray2_resize_colsize = (colsize); \
  if( __zarray2_resize_rowsize >= 0 && __zarray2_resize_rowsize <= zArray2RowCapacity(array) && \
      __zarray2_resize_colsize >= 0 && __zarray2_resize_colsize <= zArray2ColCapacity(array) ){ \
    zArray2SetRowSize( array, __zarray2_resize_rowsize ); \
    zArray2SetColSize( array, __zarray2_resize_colsize ); \
  } else{ \
    ZRUNERROR( ZEDA_ERR_ARRAY2_UNABLETORESIZE, __zarray2_resize_rowsize, __zarray2_resize_colsize, zArray2RowCapacity(array), zArray2ColCapacity(array) ); \
  } \
} while(0)

#define zArray2PosIsValid(array,r,c) ( (r) < zArray2RowSize(array) && (r) >= 0 && (c) < zArray2ColSize(array) && (c) >= 0 )

/* NOTE: do not use the following macro before allocating buffer */
#define zArray2ElemSize(array)        ( zArray2Buf(array) ? sizeof(*zArray2Buf(array)) : 0 )

#define zArray2ElemNC(array,i,j)      ( &zArray2RowBufNC(array,i)[(j)] )
#define zArray2Elem(array,i,j)        ( zArray2PosIsValid(array,i,j) ? zArray2ElemNC(array,i,j) : NULL )
#define zArray2SetElemNC(array,i,j,d) memcpy( (void *)zArray2ElemNC(array,i,j), (void *)(d), zArray2ElemSize(array) )
#define zArray2SetElem(array,i,j,d)   ( zArray2PosIsValid(array,i,j) ? zArray2SetElemNC(array,i,j,d) : NULL )

/*! \brief assign a buffer and its row and column sizes to a two-dimensional array. */
#define zArray2Assign(array,rowsize,colsize,buf) do{ \
  zArray2SetRowSize( array, ( zArray2RowCapacity(array) = (rowsize) ) ); \
  zArray2SetColSize( array, ( zArray2ColCapacity(array) = (colsize) ) ); \
  zArray2SetBuf( array, buf ); \
  (array)->mode = ZEDA_ARRAY_BORROWED; \
} while(0)

/*! \brief initialize a two-dimensional array. */
#define zArray2Init(array) do{ \
  zArray2SetRowSize( array, ( zArray2RowCapacity(array) = 0 ) ); \
  zArray2SetColSize( array, ( zArray2ColCapacity(array) = 0 ) ); \
  zArray2SetBuf( array, NULL ); \
  (array)->mode = ZEDA_ARRAY_NONE; \
} while(0)

/*! \brief allocate an array.
 * \param array array class instance to be allocated.
 * \param type the data type of the array cells.
 * \param n the number of cells.
 */
#define zArray2Alloc(array,type,rowsize,colsize) do{ \
  int __zarray2_alloc_rowsize, __zarray2_alloc_colsize; \
  __zarray2_alloc_rowsize = (rowsize); \
  __zarray2_alloc_colsize = (colsize); \
  zArray2Init( array ); \
  if( __zarray2_alloc_rowsize > 0 && __zarray2_alloc_colsize > 0 && !( zArray2SetBuf( array, zAlloc( type, __zarray2_alloc_rowsize * __zarray2_alloc_colsize ) ) ) ){ \
    ZALLOCERROR(); \
  } else{ \
    zArray2SetRowSize( array, ( zArray2RowCapacity(array) = __zarray2_alloc_rowsize ) ); \
    zArray2SetColSize( array, ( zArray2ColCapacity(array) = __zarray2_alloc_colsize ) ); \
    if( zArray2Buf(array) ) (array)->mode = ZEDA_ARRAY_ALLOCATED; \
  } \
} while(0)

/*! \brief clone a two-dimensional array.
 *
 * zArray2Clone() clones a two-dimensional array \a src to another array \a dest.
 */
#define zArray2Clone(type,src,dest) do{ \
  zArray2Init( dest ); \
  if( ( zArray2SetBuf( dest, (type *)zCloneMem( zArray2Buf(src), sizeof(type)*zArray2RowCapacity(src)*zArray2ColCapacity(src) ) ) ) ){ \
    zArray2RowCapacity(dest) = zArray2RowCapacity(src); \
    zArray2ColCapacity(dest) = zArray2ColCapacity(src); \
    zArray2SetRowSize( dest, zArray2RowSize(src) ); \
    zArray2SetColSize( dest, zArray2ColSize(src) ); \
    (dest)->mode = ZEDA_ARRAY_ALLOCATED; \
  } else{ \
    ZALLOCERROR(); \
  } \
} while(0)

/*! \brief free an array.
 * \param array a pointer to the array to be freed.
 */
#define zArray2Free(array) do{\
  if( zArray2IsAllocated(array) ) _zFree( zArray2Buf(array) );\
  zArray2Init( array );\
} while(0)

/*! \} */

/* ********************************************************** */
/*! \defgroup arrayn universal array operations of an arbitrary rank.
 * \{ *//* ************************************************** */

/*! \def ZEDA_DEF_ARRAY_N_CLASS(array_t,cell_t)
 * \brief generate array class of an arbitrary rank.
 *
 * A macro ZEDA_DEF_ARRAY_N_CLASS() can generate a new array class of an arbitrary rank,
 * which consists of the mode of the buffer (see zArrayMode), the rank, the size, the capacity
 * and the stride of each axis, and the pointer to the array buffer.
 * \a array_t is the class name to be defined.
 * \a cell_t is the class name of the data to be arrayed.
 *
 * Elements are stored in the row-major order. The stride of an axis is the distance between
 * adjacent elements along the axis counted in elements. The strides of an array allocated by
 * zArrayNAlloc() are determined from the capacities, so that the last axis is contiguous and the
 * size of each axis can be increased up to the capacity without moving the other elements.
 * An array of rank 0 has one element.
 *
 * The sizes, the capacities and the strides are always allocated by the array itself, even if
 * the buffer is borrowed. Hence, an array has to be freed by zArrayNFree() (or the destructor
 * in C++) whatever the mode is.
 * An empty array (ZEDA_ARRAY_NONE) has rank 0 and no element.
 *
 * Every operation that makes an array (zArrayNAlloc(), zArrayNAllocCapacity(), zArrayNAllocList(),
 * zArrayNClone(), zArrayNAssign(), zArrayNAssignContiguous(), zArrayNSelect() and zArrayNSlice())
 * frees the previous contents of the destination. Hence, the destination has to be initialized
 * by zArrayNInit() (or the constructor in C++) or zero-cleared in advance.
 *
 * In C++, the array is allocated by the constructor array_t(int _rank, const int _size[]),
 * borrows a buffer by the constructor array_t(int _rank, const int _size[], const int _stride[],
 * cell_t *_buf), and is freed by the destructor.
 * The copy constructor and the copy assignment are not available.
 */
#ifdef __cplusplus
#define ZEDA_DEF_ARRAY_N_CLASS(array_t,cell_t) \
struct array_t{ \
  zArrayMode mode; \
  int rank; \
  int *size; \
  int *capacity; \
  int *stride; \
  cell_t *buf; \
  array_t() : mode{ZEDA_ARRAY_NONE}, rank{0}, size{NULL}, capacity{NULL}, stride{NULL}, buf{NULL} {} \
  array_t(int _rank, const int _size[]) : array_t() { zArrayNAlloc( this, _rank, _size ); } \
  array_t(int _rank, const int _size[], const int _stride[], cell_t *_buf) : array_t() { zArrayNAssign( this, _rank, _size, _stride, _buf ); } \
  array_t(const array_t &) = delete; \
  array_t &operator=(const array_t &) = delete; \
  ~array_t(){ zArrayNFree( this ); } \
  array_t *init(){ zArrayNInit( this ); return this; } \
  array_t *alloc(int _rank, const int _size[], const int _capacity[]=NULL){ return zArrayNAllocCapacity( this, _rank, _size, _capacity ) ? this : NULL; } \
  array_t *clone(array_t *dest) const { return zArrayNClone( this, dest ) ? dest : NULL; } \
  array_t *clone(array_t &dest) const { return clone( &dest ); } \
  array_t *assign(int _rank, const int _size[], const int _stride[], cell_t *_buf){ return zArrayNAssign( this, _rank, _size, _stride, _buf ) ? this : NULL; } \
  array_t *assignContiguous(int _rank, const int _size[], cell_t *_buf){ return zArrayNAssignContiguous( this, _rank, _size, _buf ) ? this : NULL; } \
  array_t *select(const array_t *src, int axis, int pos){ return zArrayNSelect( src, axis, pos, this ) ? this : NULL; } \
  array_t *select(const array_t &src, int axis, int pos){ return select( &src, axis, pos ); } \
  array_t *slice(const array_t *src, int axis, int start, int len){ return zArrayNSlice( src, axis, start, len, this ) ? this : NULL; } \
  array_t *slice(const array_t &src, int axis, int start, int len){ return slice( &src, axis, start, len ); } \
  void _free(){ zArrayNFree( this ); } \
  void moveto(array_t *dest){ zArrayNMoveTo( this, dest ); } \
  void moveto(array_t &dest){ zArrayNMoveTo( this, &dest ); } \
  bool isAllocated() const { return zArrayNIsAllocated( this ); } \
  bool isBorrowed() const { return zArrayNIsBorrowed( this ); } \
  int elemNum() const { return zArrayNElemNum( this ); } \
  bool sizeIs(int _rank, const int _size[]) const { return zArrayNSizeIs( this, _rank, _size ); } \
  bool sizeIsEqual(const array_t *a) const { return zArrayNSizeIsEqual( this, a ); } \
  bool sizeIsEqual(const array_t &a) const { return zArrayNSizeIsEqual( this, &a ); } \
  cell_t *getNC(const int idx[]) const { return zArrayNElemNC( this, idx ); } \
  cell_t *get(const int idx[]) const { return zArrayNElem( this, idx ); } \
  bool copy(array_t *dest) const { return zArrayNCopy( this, dest ); } \
  bool copy(array_t &dest) const { return copy( &dest ); } \
  bool insert(int axis, int pos, int n, const cell_t *val){ return zArrayNInsert( this, axis, pos, n, val ); } \
  bool _delete(int axis, int pos, int n){ return zArrayNDelete( this, axis, pos, n ); } \
  bool reserve(int axis, int _capacity){ return zArrayNReserve( this, axis, _capacity ); } \
  bool shrink(){ return zArrayNShrink( this ); } \
}
#else
#define ZEDA_DEF_ARRAY_N_CLASS(array_t,cell_t) \
typedef struct{ \
  zArrayMode mode; \
  int rank; \
  int *size; \
  int *capacity; \
  int *stride; \
  cell_t *buf; \
} array_t
#endif /* __cplusplus */

/*! \struct _zArrayN
 * \brief common structure of arrays of an arbitrary rank.
 *
 * The functions which manipulate arrays of an arbitrary rank irrespective of the type of elements
 * accept a pointer to this structure, to which an array defined by ZEDA_DEF_ARRAY_N_CLASS() is
 * cast. The size of an element is given separately. The macros zArrayN...() do it.
 */
typedef struct{
  zArrayMode mode;
  int rank;
  int *size;
  int *capacity;
  int *stride;
  void *buf;
} _zArrayN;

#define zArrayNIsAllocated(array)  ( (array)->mode == ZEDA_ARRAY_ALLOCATED )
#define zArrayNIsBorrowed(array)   ( (array)->mode == ZEDA_ARRAY_BORROWED )
#define zArrayNRank(array)         (array)->rank
#define zArrayNSize(array,i)       (array)->size[(i)]
#define zArrayNCapacity(array,i)   (array)->capacity[(i)]
#define zArrayNStride(array,i)     (array)->stride[(i)]
#define zArrayNBuf(array)          (array)->buf
/*! \brief size of an element of an array. */
#define zArrayNElemSize(array)     sizeof(*(array)->buf)

/*! \brief the number of elements that can be added along an axis without reallocation. */
#define zArrayNCapacityLeft(array,axis) ( zArrayNIsAllocated(array) ? zArrayNCapacity(array,axis) - zArrayNSize(array,axis) : 0 )

/*! \brief initialize an array of an arbitrary rank to be empty. */
#define zArrayNInit(array) do{ \
  (array)->mode = ZEDA_ARRAY_NONE; \
  (array)->rank = 0; \
  (array)->size = (array)->capacity = (array)->stride = NULL; \
  (array)->buf = NULL; \
} while(0)

/*! \brief allocate and free an array of an arbitrary rank.
 *
 * zArrayNAlloc() allocates an array \a array of rank \a rank, the sizes of whose axes are given by
 * an array \a size. The capacity of each axis is the same with the size.
 * zArrayNAllocCapacity() allocates \a array of rank \a rank, the sizes of whose axes are given by
 * \a size, and the capacities of whose axes are given by \a capacity. If \a capacity is the null
 * pointer, the capacities are the same with the sizes. A capacity smaller than the size is replaced
 * with the size.
 * zArrayNAllocList() allocates \a array of rank \a rank, the sizes of whose axes are given by the
 * following variable arguments of int type. \a elemsize is the size of an element, which can be
 * given by zArrayNElemSize(array).
 * All elements of the allocated array are zero-cleared.
 *
 * zArrayNFree() frees the sizes, the capacities and the strides of \a array, and also the buffer
 * if it is allocated by \a array itself. \a array becomes empty. The structure \a array itself is
 * not freed.
 * \return
 * zArrayNAlloc(), zArrayNAllocCapacity() and zArrayNAllocList() return the true value if they
 * succeed. Otherwise, they return the false value, and \a array is empty.
 */
__ZEDA_EXPORT bool _zArrayNAllocCapacity(_zArrayN *array, size_t elemsize, int rank, const int size[], const int capacity[]);
__ZEDA_EXPORT bool zArrayNAllocList(void *array, size_t elemsize, int rank, ...);
__ZEDA_EXPORT void _zArrayNFree(_zArrayN *array);
#define zArrayNAlloc(array,rank,size) zArrayNAllocCapacity( array, rank, size, NULL )
#define zArrayNAllocCapacity(array,rank,size,capacity) _zArrayNAllocCapacity( (_zArrayN *)(array), zArrayNElemSize(array), rank, size, capacity )
#define zArrayNFree(array) _zArrayNFree( (_zArrayN *)(array) )

/*! \brief move an array of an arbitrary rank to another.
 *
 * zArrayNMoveTo() moves an array \a src to another \a dest. \a dest is freed in advance, and \a src
 * becomes empty.
 */
__ZEDA_EXPORT void _zArrayNMoveTo(_zArrayN *src, _zArrayN *dest);
#define zArrayNMoveTo(src,dest) _zArrayNMoveTo( (_zArrayN *)(src), (_zArrayN *)(dest) )

/*! \brief clone an array of an arbitrary rank.
 *
 * zArrayNClone() allocates \a dest with the same sizes and capacities with \a src, and copies the
 * elements of \a src to it. The capacities of \a dest are the same with the sizes if \a src
 * borrows its buffer.
 * \return
 * zArrayNClone() returns the true value if it succeeds. Otherwise, it returns the false value, and
 * \a dest is empty.
 */
__ZEDA_EXPORT bool _zArrayNClone(const _zArrayN *src, _zArrayN *dest, size_t elemsize);
#define zArrayNClone(src,dest) _zArrayNClone( (const _zArrayN *)(src), (_zArrayN *)(dest), zArrayNElemSize(src) )

/*! \brief make an array of an arbitrary rank borrow a buffer.
 *
 * zArrayNAssign() makes \a array of rank \a rank borrow a buffer \a buf, the sizes and the strides
 * of whose axes are given by \a size and \a stride, respectively. \a size and \a stride are copied.
 * The capacities are the same with the sizes.
 * zArrayNAssignContiguous() does the same with zArrayNAssign() for a buffer in which elements are
 * contiguously stored in the row-major order.
 * \return
 * zArrayNAssign() and zArrayNAssignContiguous() return the true value if they succeed. Otherwise,
 * they return the false value, and \a array is empty.
 */
__ZEDA_EXPORT bool _zArrayNAssign(_zArrayN *array, int rank, const int size[], const int stride[], void *buf);
#define zArrayNAssign(array,rank,size,stride,buf) _zArrayNAssign( (_zArrayN *)(array), rank, size, stride, (void *)(buf) )
#define zArrayNAssignContiguous(array,rank,size,buf) _zArrayNAssign( (_zArrayN *)(array), rank, size, NULL, (void *)(buf) )

/*! \brief make an array of an arbitrary rank borrow a part of another.
 *
 * zArrayNSelect() makes \a view of rank one less than that of \a src borrow the sub-array of \a src
 * at \a pos along an axis \a axis.
 * zArrayNSlice() makes \a view of the same rank with \a src borrow a range of \a len sub-arrays of
 * \a src from \a start along \a axis.
 * \a view has to differ from \a src.
 * \return
 * zArrayNSelect() and zArrayNSlice() return the true value if they succeed. If the specified range is
 * invalid or they fail to allocate memory, they return the false value, and \a view is empty.
 */
__ZEDA_EXPORT bool _zArrayNSlice(const _zArrayN *src, int axis, int start, int len, bool select, _zArrayN *view, size_t elemsize);
#define zArrayNSelect(src,axis,pos,view) _zArrayNSlice( (const _zArrayN *)(src), axis, pos, 1, true, (_zArrayN *)(view), zArrayNElemSize(src) )
#define zArrayNSlice(src,axis,start,len,view) _zArrayNSlice( (const _zArrayN *)(src), axis, start, len, false, (_zArrayN *)(view), zArrayNElemSize(src) )

/*! \brief check an axis and a range along it of an array of an arbitrary rank.
 *
 * zArrayNAxisIsValid() checks if \a axis is a valid axis of \a array.
 * zArrayNRangeIsValid() checks if the range [\a start, \a start + \a len) is valid along \a axis.
 * They output an error message if invalid.
 */
__ZEDA_EXPORT bool _zArrayNAxisIsValid(const _zArrayN *array, int axis);
__ZEDA_EXPORT bool _zArrayNRangeIsValid(const _zArrayN *array, int axis, int start, int len);
#define zArrayNAxisIsValid(array,axis) _zArrayNAxisIsValid( (const _zArrayN *)(array), axis )
#define zArrayNRangeIsValid(array,axis,start,len) _zArrayNRangeIsValid( (const _zArrayN *)(array), axis, start, len )

/*! \brief the number of elements of an array of an arbitrary rank (0 for an empty array). */
__ZEDA_EXPORT int _zArrayNElemNum(const _zArrayN *array);
#define zArrayNElemNum(array) _zArrayNElemNum( (const _zArrayN *)(array) )

/*! \brief check sizes of arrays of an arbitrary rank.
 *
 * zArrayNSizeIs() checks if \a array has rank \a rank and the sizes \a size.
 * zArrayNSizeIsEqual() checks if \a array1 and \a array2 have the same rank and sizes.
 */
__ZEDA_EXPORT bool _zArrayNSizeIs(const _zArrayN *array, int rank, const int size[]);
__ZEDA_EXPORT bool _zArrayNSizeIsEqual(const _zArrayN *array1, const _zArrayN *array2);
#define zArrayNSizeIs(array,rank,size) _zArrayNSizeIs( (const _zArrayN *)(array), rank, size )
#define zArrayNSizeIsEqual(array1,array2) _zArrayNSizeIsEqual( (const _zArrayN *)(array1), (const _zArrayN *)(array2) )

/*! \brief pointer to an element of an array of an arbitrary rank.
 *
 * zArrayNElem() returns a pointer to the element of \a array at an index \a idx, which is an array
 * of the same number of integers with the rank of \a array. If \a idx is out of the range, the
 * null pointer is returned. zArrayNElemNC() does not check the range.
 * zArrayNElem1NC(), zArrayNElem2NC() and zArrayNElem3NC() return a pointer to the element of
 * an array of rank 1, 2 and 3, respectively, without checking the range.
 */
__ZEDA_EXPORT int _zArrayNOffset(const _zArrayN *array, const int idx[]);
__ZEDA_EXPORT bool _zArrayNIdxIsValid(const _zArrayN *array, const int idx[]);
#define zArrayNElemNC(array,idx) ( (array)->buf + _zArrayNOffset( (const _zArrayN *)(array), idx ) )
#define zArrayNElem(array,idx)   ( _zArrayNIdxIsValid( (const _zArrayN *)(array), idx ) ? zArrayNElemNC(array,idx) : NULL )
#define zArrayNElem1NC(array,i)     ( (array)->buf + (i)*(array)->stride[0] )
#define zArrayNElem2NC(array,i,j)   ( (array)->buf + (i)*(array)->stride[0] + (j)*(array)->stride[1] )
#define zArrayNElem3NC(array,i,j,k) ( (array)->buf + (i)*(array)->stride[0] + (j)*(array)->stride[1] + (k)*(array)->stride[2] )

/*! \brief scan of an array of an arbitrary rank by rows of uniformly strided elements.
 *
 * An element-wise operation of arrays can be done by scanning rows, each of which consists of the
 * last axes along which elements are laid with a uniform stride. The address of the head of a row is
 * computed only for the remaining outer axes, which is effective for an array whose last axis is
 * short.
 *
 * zArrayNUniformAxis() returns the first of the last axes of \a array along which elements are laid
 * with a uniform stride (the stride of the last axis).
 * zArrayNRowsInit() sets \a rows for the rows of \a array, each of which consists of the axes at
 * and after \a axis. The rows are scanned as follows.
 * \code
 * zArrayNRows rows;
 * zArrayNRows1( &rows, array );
 * for( i=0; i<rows.num; i++ )
 *   for( p=zArrayNRowsBuf(&rows,array,i), j=0; j<rows.len; j++, p+=zArrayNRowStride(array) ) ...
 * \endcode
 * zArrayNRows1() sets \a rows for the rows of an array \a array. zArrayNRows2() and zArrayNRows3()
 * set \a rows for the rows common to two and three arrays of the same sizes, respectively.
 * zArrayNRowsBuf() returns the pointer to the head of the \a i th row of \a array.
 * zArrayNOuterOffset() returns the offset of the head of the \a i th sub-array consisting of the
 * axes at and after \a axis of \a array.
 * The number of rows of an empty array is zero.
 */
typedef struct{
  int axis; /*!< the first axis of a row */
  int num;  /*!< the number of rows */
  int len;  /*!< the number of elements of a row */
} zArrayNRows;

__ZEDA_EXPORT int _zArrayNUniformAxis(const _zArrayN *array);
__ZEDA_EXPORT zArrayNRows *_zArrayNRowsInit(zArrayNRows *rows, const _zArrayN *array, int axis);
__ZEDA_EXPORT int _zArrayNOuterOffset(const _zArrayN *array, int axis, int i);
#define zArrayNUniformAxis(array) _zArrayNUniformAxis( (const _zArrayN *)(array) )
#define zArrayNRowsInit(rows,array,axis) _zArrayNRowsInit( rows, (const _zArrayN *)(array), axis )
#define zArrayNRows1(rows,a)       zArrayNRowsInit( rows, a, zArrayNUniformAxis( a ) )
#define zArrayNRows2(rows,a1,a2)   zArrayNRowsInit( rows, a1, zMax( zArrayNUniformAxis( a1 ), zArrayNUniformAxis( a2 ) ) )
#define zArrayNRows3(rows,a1,a2,a3) zArrayNRowsInit( rows, a1, zMax( zMax( zArrayNUniformAxis( a1 ), zArrayNUniformAxis( a2 ) ), zArrayNUniformAxis( a3 ) ) )
#define zArrayNOuterOffset(array,axis,i) _zArrayNOuterOffset( (const _zArrayN *)(array), axis, i )
#define zArrayNRowsBuf(rows,array,i) ( (array)->buf + zArrayNOuterOffset( array, (rows)->axis, i ) )

/*! \brief rows of an array of an arbitrary rank.
 *
 * A row of an array is a sequence of elements along the last axis. An array of rank r has (the
 * product of the sizes of the first r-1 axes) rows.
 * zArrayNRowNum() returns the number of rows of \a array.
 * zArrayNRowLen() returns the size of the last axis of \a array (1 for an array of rank 0).
 * zArrayNRowStride() returns the stride of the last axis of \a array (1 for an array of rank 0).
 * zArrayNRowBufNC() returns a pointer to the first element of the \a i th row of \a array.
 */
__ZEDA_EXPORT int _zArrayNRowNum(const _zArrayN *array);
#define zArrayNRowNum(array)     _zArrayNRowNum( (const _zArrayN *)(array) )
#define zArrayNRowLen(array)     ( (array)->rank > 0 ? (array)->size[(array)->rank-1] : 1 )
#define zArrayNRowStride(array)  ( (array)->rank > 0 ? (array)->stride[(array)->rank-1] : 1 )
#define zArrayNRowBufNC(array,i) ( (array)->buf + zArrayNOuterOffset( array, (array)->rank > 0 ? (array)->rank-1 : 0, i ) )

/*! \brief copy an array of an arbitrary rank.
 *
 * zArrayNCopy() copies elements of an array \a src to another \a dest. They have to have the same sizes.
 * zArrayNCopyNC() does not check the sizes.
 * \return
 * zArrayNCopy() returns the false value if the sizes of \a src and \a dest are different. Otherwise,
 * it returns the true value.
 */
__ZEDA_EXPORT void _zArrayNCopyNC(const _zArrayN *src, _zArrayN *dest, size_t elemsize);
__ZEDA_EXPORT bool _zArrayNCopy(const _zArrayN *src, _zArrayN *dest, size_t elemsize);
#define zArrayNCopyNC(src,dest) _zArrayNCopyNC( (const _zArrayN *)(src), (_zArrayN *)(dest), zArrayNElemSize(src) )
#define zArrayNCopy(src,dest) _zArrayNCopy( (const _zArrayN *)(src), (_zArrayN *)(dest), zArrayNElemSize(src) )

/*! \brief insert and delete sub-arrays along an axis of an array of an arbitrary rank.
 *
 * zArrayNInsert() inserts \a n sub-arrays at \a pos along an axis \a axis of an array \a array, all
 * elements of which are copied from \a val (a pointer to an element). The sub-arrays at and after
 * \a pos are moved backward.
 * zArrayNDelete() deletes \a n sub-arrays from \a pos along \a axis of \a array. The sub-arrays after
 * them are moved forward.
 * Neither of them allocates memory; zArrayNInsert() fails if the capacity of \a axis is not enough.
 * Use zArrayNReserve() in advance to increase the capacity.
 *
 * zArrayNReserve() increases the capacity of \a axis of \a array to \a capacity. It reallocates the
 * buffer if \a capacity is larger than the current capacity, and does nothing otherwise.
 * zArrayNShrink() decreases the capacities of all axes of \a array to the sizes, which reallocates
 * the buffer if any capacity is larger than the size.
 * The elements of \a array are kept in both functions, while the pointers to them become invalid if
 * the buffer is reallocated.
 *
 * None of them can be applied to an array that borrows its buffer.
 * \return
 * zArrayNInsert() and zArrayNDelete() return the true value if they succeed. If the range is invalid,
 * the capacity is not enough or \a array borrows its buffer, they return the false value without
 * changing \a array.
 * zArrayNReserve() and zArrayNShrink() return the true value if they succeed, or the false value if
 * they fail to allocate memory or \a array borrows its buffer, in which case \a array is not changed.
 */
__ZEDA_EXPORT bool _zArrayNInsert(_zArrayN *array, int axis, int pos, int n, const void *val, size_t elemsize);
__ZEDA_EXPORT bool _zArrayNDelete(_zArrayN *array, int axis, int pos, int n, size_t elemsize);
__ZEDA_EXPORT bool _zArrayNReserve(_zArrayN *array, int axis, int capacity, size_t elemsize);
__ZEDA_EXPORT bool _zArrayNShrink(_zArrayN *array, size_t elemsize);
#define zArrayNInsert(array,axis,pos,n,val) _zArrayNInsert( (_zArrayN *)(array), axis, pos, n, (const void *)(val), zArrayNElemSize(array) )
#define zArrayNDelete(array,axis,pos,n) _zArrayNDelete( (_zArrayN *)(array), axis, pos, n, zArrayNElemSize(array) )
#define zArrayNReserve(array,axis,capacity) _zArrayNReserve( (_zArrayN *)(array), axis, capacity, zArrayNElemSize(array) )
#define zArrayNShrink(array) _zArrayNShrink( (_zArrayN *)(array), zArrayNElemSize(array) )

/*! \} */

__END_DECLS

#endif /* __ZEDA_ARRAY_H__ */
