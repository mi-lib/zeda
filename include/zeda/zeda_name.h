/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_name.h
 * \brief common named class.
 * \author Zhidao
 */

#ifndef __ZEDA_NAME_H__
#define __ZEDA_NAME_H__

#include <zeda/zeda_misc.h>

__BEGIN_DECLS

/*! \def Z_NAMED_CLASS
 * \brief an inheritance of named class.
 *
 * Z_NAMED_CLASS macro works as a keyword to inherit a
 * named class, namely, a class which can be identified
 * by a string.
 *
 * The inheritance can have a string to represent its
 * name, which is referred by zName(). Use zNameSet()
 * to set the name. Use zNameFree() to free the name
 * string.
 *
 * When searching an instance with a name \a name from
 * an array of the class, call zNameFind( array, n, name, ptr );
 * where \a array is the pointer to array, \a n is the
 * size of the array, \a name is a string to be referred,
 * and \a ptr is a pointer to the element found. If it
 * fails to find a corresponding element, the null pointer
 * set for \a ptr.
 */
#define Z_NAMED_CLASS    char *name

/*! \brief the default name for no-name. */
#define ZNONAME          "noname"

#define zNamePtr(c)      (c)->name
#define zNameSetPtr(c,p) ( (c)->name = (p) )
#define zName(c)         ( (c) && zNamePtr(c) ? zNamePtr(c) : (char *)ZNONAME )
#define zNameSet(c,n)    zNameSetPtr( c, zStrClone( (char *)n ) )
#define zNameFree(c)     zFree( zNamePtr(c) )

#define zNameFind(array,n,name,ptr) do{\
  int __z_name_find_id;\
  int __z_name_find_n;\
  const char *__z_name_find_name;\
  __z_name_find_n = (n);\
  __z_name_find_name = (name);\
  (ptr) = NULL;\
  if( __z_name_find_name != NULL && strcmp( __z_name_find_name, ZNONAME ) && (array) != NULL )\
    for( __z_name_find_id=0; __z_name_find_id<__z_name_find_n; __z_name_find_id++ )\
      if( zNamePtr( &(array)[__z_name_find_id] ) &&\
          !strcmp( __z_name_find_name, zName( (&(array)[__z_name_find_id]) ) ) ){\
        (ptr) = &(array)[__z_name_find_id];\
        break;\
      }\
} while(0)

__END_DECLS

#endif /* __ZEDA_NAME_H__ */
