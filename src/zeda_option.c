/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 *
 * zeda_option - command line option manipulation.
 */

#include <zeda/zeda_option.h>

#ifndef __KERNEL__

/* ********************************************************** */
/* CLASS: zOption
 * command line option
 * ********************************************************** */

/* display command line help. */
void zOptionHelp(zOption *opts)
{
  zOption *op;

  for( op=opts; op->key || op->longkey; op++ ){
    if( op->key && op->longkey )
      printf( "\t-%s, --%s", op->key, op->longkey );
    else
    if( op->key )
      printf( "\t-%s\t", op->key );
    else
      printf( "\t--%s\t", op->longkey );
    if( op->arg_guide )
      printf( "\t%s", op->arg_guide );
    if( op->desc )
      printf( "\t%s", op->desc );
    printf( "\n" );
  }
}

/* diagnosis option flags (for debug). */
void zOptionDiag(zOption *opts)
{
  zOption *op;

  for( op=opts; op->key || op->longkey; op++ ){
    if( op->key )
      eprintf( "-%s", op->key );
    else
      eprintf( "--%s", op->longkey );
    eprintf( "-> %s [%s]\n", op->arg ? op->arg : "NULL", zBoolStr(op->flag) );
  }
}

/* find option structure by a key. */
static bool _zOptionFindKey(zOption *opts, char *key, zOption **cur);
static bool _zOptionFindLongKey(zOption *opts, char *key, zOption **cur);

bool _zOptionFindKey(zOption *opts, char *key, zOption **cur)
{
  zOption *op;

  for( op=opts; op->key || op->longkey; op++ )
    if( op->key && strcmp( op->key, key ) == 0 ){
      op->flag = true;
      *cur = op->arg_guide ? op : NULL;
      return true;
    }
  ZRUNWARN( ZEDA_WARN_UNKNOWNOPT, key );
  return false;
}

/* find option structure by a long key. */
bool _zOptionFindLongKey(zOption *opts, char *key, zOption **cur)
{
  zOption *op;

  for( op=opts; op->key || op->longkey; op++ )
    if( op->longkey && !strcmp( op->longkey, key ) ){
      op->flag = true;
      *cur = op->arg_guide ? op : NULL;
      return true;
    }
  ZRUNWARN( ZEDA_WARN_UNKNOWNOPT, key );
  return false;
}

/* read command line options. */
bool zOptionRead(zOption *opts, char **argv, zStrAddrList *arglist)
{
  zOption *cur;
  bool cnt;
  bool ret = true;

  if( arglist ) zListInit( arglist );
  for( cur=NULL, cnt=false; *argv; argv++ ){
    if( (*argv)[0] != '-' || cnt ){
      if( cur ){
        cur->arg = *argv;
        cnt = false;
        cur = NULL;
      } else{
        if( arglist && !zStrAddrListAdd( arglist, *argv ) )
          ret = false;
      }
      continue;
    }
    if( (*argv)[1] != '-' ){
      ret = _zOptionFindKey( opts, *argv+1, &cur );
    } else
    if( (*argv)[2] ){
      ret = _zOptionFindLongKey( opts, *argv+2, &cur );
    } else
      cnt = true;
  }
  return ret;
}

/* ********************************************************** */
/* integer range
 * ********************************************************** */

/* parse integer range notation. */
void zParseIntRange(char *expr, int *from, int *to)
{
  char *cp;

  *from = *to = Z_INTRANGE_BORDER;
  if( !( cp = strchr( expr, '-' ) ) )
    *from = *to = atoi( expr );
  else{
    if( cp != expr )    *from = atoi( expr );
    if( *++cp != '\0' ) *to = atoi( cp );
  }
}

/* ********************************************************** */
/* commandline argument
 * ********************************************************** */

/* get next command line argument. */
char *zGetArg(char ***argv)
{
  char *arg;

  if( **argv != NULL ){
    arg = **argv;
    ( *argv )++;
    return arg;
  }
  return NULL;
}

#endif /* __KERNEL__ */
