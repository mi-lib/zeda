#include <zeda/zeda.h>

ZEDA_DEF_HEAP_CLASS( ,Tree, int )
ZEDA_DEF_HEAP_CLASS_METHOD( Tree, int, NULL, NULL )

int TreeComp(Tree *node1, Tree *node2, void *util)
{
  return node1->data <= node2->data ? 1 : 0;
}

#define N 10000

bool check_heap(Tree *tree)
{
  Tree *node = tree->get( TreeComp, NULL );
  int prev = node->data;
  free( node );
  bool result = true;
  while( !tree->isEmpty() ){
    if( ( node = tree->get( TreeComp, NULL ) )->data < prev ) result = false;
    free( node );
  }
  tree->destroy();
  return result;
}

void assert_heap(void)
{
  Tree tree;
  for(int i=0; i<N; i++ ){
    int val = zRandI(0,10);
    tree.add( &val, TreeComp, NULL );
  }
  zAssert( C++::zHeap.add, check_heap( &tree ) );
}

void assert_heapify(void)
{
  Tree tree;
  for(int i=0; i<N; i++ ){
    int val = zRandI(0,10);
    tree.addComplete( &val );
  }
  tree.heapify( TreeComp, NULL );
  zAssert( C++::zHeap.heapify, check_heap( &tree ) );
}

/* a heap of pointers, where the data type is directly given as a pointer type */
ZEDA_DEF_HEAP_CLASS( , PTree, int* )
ZEDA_DEF_HEAP_CLASS_METHOD( PTree, int*, NULL, NULL )

int PTreeComp(PTree *node1, PTree *node2, void *util)
{
  return *node1->data <= *node2->data ? 1 : 0;
}

void assert_heap_pointer(void)
{
  PTree tree;
  int val[] = { 2, 0, 1 };
  bool result = true;

  for( int i=0; i<3; i++ ){
    int *vp = &val[i];
    tree.add( &vp, PTreeComp, NULL );
  }
  for( int i=0; i<3; i++ ){
    PTree *node = tree.get( PTreeComp, NULL );
    if( !node || *node->data != i ) result = false;
    free( node );
  }
  if( tree.get( PTreeComp, NULL ) ) result = false; /* empty */
  zAssert( C++::zHeap (pointer type and empty heap), result );
}

int main(int argc, char *argv[])
{
  zRandInit();
  assert_heap();
  assert_heapify();
  assert_heap_pointer();
  return 0;
}
