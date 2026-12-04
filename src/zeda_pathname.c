/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 *
 * zeda_pathname - pathname manipulations.
 */

#include <zeda/zeda_pathname.h>

#ifndef __KERNEL__

/* get suffix of a pathname. */
char *zGetSuffix(const char *name)
{
  char *cp;

  return ( cp = (char *)strrchr( name, '.' ) ) ? cp+1 : NULL;
}

/* put a suffix at a position of a pathname; return the null pointer if the buffer is short. */
static char *_zPutSuffix(const char *org, size_t len, const char *suffix, char *dest, size_t size)
{
  size_t len_suffix;

  if( len + 1 + ( len_suffix = strlen( suffix ) ) >= size ) return NULL;
  memmove( dest, org, len );
  dest[len] = '.';
  memcpy( dest+len+1, suffix, len_suffix+1 );
  return dest;
}

/* append suffix to a pathname unconditionally. */
char *zAppendSuffix(const char *org, const char *suffix, char *dest, size_t size)
{
  if( !_zPutSuffix( org, strlen( org ), suffix, dest, size ) ){
    ZRUNERROR( ZEDA_ERR_TOOLONG_PATHNAME, org, suffix );
    return NULL;
  }
  return dest;
}

/* concatenate suffix to a pathname. */
char *zAddSuffix(const char *org, const char *suffix, char *dest, size_t size)
{
  char *sfx;
  size_t len;

  len = strlen( org );
  if( ( sfx = zGetSuffix( org ) ) && strcmp( sfx, suffix ) == 0 ){
    if( len >= size ){
      ZRUNERROR( ZEDA_ERR_TOOLONG_PATHNAME, org, suffix );
      return NULL;
    }
    return (char *)memmove( dest, org, len+1 );
  }
  if( !_zPutSuffix( org, len, suffix, dest, size ) ){
    ZRUNERROR( ZEDA_ERR_TOOLONG_PATHNAME, org, suffix );
    return NULL;
  }
  return dest;
}

/* replace suffix of a pathname. */
char *zReplaceSuffix(const char *org, const char *suffix, char *dest, size_t size)
{
  char *sfx;
  size_t len;

  len = ( sfx = zGetSuffix( org ) ) ? (size_t)( sfx - 1 - org ) : strlen( org );
  if( !_zPutSuffix( org, len, suffix, dest, size ) ){
    ZRUNERROR( ZEDA_ERR_TOOLONG_PATHNAME, org, suffix );
    return NULL;
  }
  return dest;
}

/* cut suffix of a pathname. */
char *zCutSuffix(char *name)
{
  char *cp;

  if( ( cp = zGetSuffix( name ) ) ) *(cp-1) = '\0';
  return cp;
}

/* simplify a pathname. */
char *zGetBasename(char *path, char *name, size_t size)
{
  char *cp, *sfx;
  size_t len;

  if( !name ) return NULL;
  for( cp=path+strlen(path); cp>path; cp-- )
    if( *(cp-1) == '/' || *(cp-1) == '\\' ) break;
  len = ( sfx = zGetSuffix( cp ) ) ? (size_t)( sfx - 1 - cp ) : strlen( cp );
  if( len >= size ){
    ZRUNERROR( ZEDA_ERR_TOOLONG_BASENAME, path );
    return NULL;
  }
  memmove( name, cp, len );
  name[len] = '\0';
  return name;
}

/* directly simplify a pathname. */
char *zGetBasenameDRC(char *name)
{
  return zGetBasename( name, name, strlen(name)+1 );
}

/* get a directory name and a file name from a path. */
int zGetDirFilename(char *path, char *dirname, char *filename, size_t size)
{
  char *cp;
  int retval = 0;

  if( !dirname || !filename ) return 0;
  for( cp=path+strlen(path); cp>path; cp-- )
    if( *(cp-1) == '/' || *(cp-1) == '\\' ) break;
  zStrCopy( filename, cp, size );
  zStrCopy( dirname, path, cp - path + 1 );
  retval |= ( *filename ? 0x1 : 0 ) | ( *dirname ? 0x2 : 0 );
  return retval;
}

/* open file with specified suffix. */
FILE *zOpenFile(const char filename[], const char *suffix, const char *mode)
{
  char fullname[BUFSIZ];
  FILE *fp;

  if( ( fp = fopen( filename, mode ) ) ) return fp;
  if( !suffix ){
    ZOPENERROR( filename );
    return NULL;
  }
  if( !zAddSuffix( filename, suffix, fullname, BUFSIZ ) ) return NULL;
  if( ( fp = fopen( fullname, mode ) ) ) return fp;
  ZOPENERROR( fullname );
  return NULL;
}

#endif /* __KERNEL__ */
