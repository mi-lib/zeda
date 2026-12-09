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
 * ZEDA_ARRAY_NONE: no buffer is assigned (initialized by zArrayInit() or zArray2Init()).
 * ZEDA_ARRAY_ALLOCATED: the buffer is allocated by the array itself (zArrayAlloc(), zArrayClone(), etc.),
 * and is freed by zArrayFree() or zArray2Free() (and the destructor in C++).
 * ZEDA_ARRAY_BORROWED: the buffer is borrowed from outside (zArrayAssign() or zArray2Assign()). It is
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
  array_t *clone(const array_t *src){ \
    zArrayClone( cell_t, src, this ); \
    return this->capacity == 0 ? NULL : this; \
  } \
  array_t *clone(const array_t &src){ return this->clone( &src ); } \
  void _free(){ zArrayFree( this ); } \
  void move(array_t *src){ zArrayMove( src, this ); } \
  void move(array_t &src){ zArrayMove( &src, this ); } \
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
 * zArrayMove() moves an array pointed by \a src to another \a dest.
 * As the result, \a src will be emptied.
 * If \a dest is not empty, it is freed in advance.
 */
#define zArrayMove(src,dest) do{ \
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
  array_t *clone(const array_t *src){ \
    zArray2Clone( cell_t, src, this ); \
    return this->size[0] == src->size[0] && this->size[1] == src->size[1] ? this : NULL; \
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

__END_DECLS

#endif /* __ZEDA_ARRAY_H__ */
