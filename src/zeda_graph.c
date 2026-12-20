/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 *
 * zeda_graph - generic graph structure.
 */

#include <zeda/zeda_graph.h>

/* A node class and an edge class defined by ZEDA_DEF_GRAPH_CLASS() embed zGraphNode and zGraphEdge
 * as the first members, respectively. Since a pointer to a structure and a pointer to its first
 * member are convertible to each other (C99 6.7.2.1p15), the following functions touch only the
 * base classes, which avoids aliasing a typed structure with another structure.
 * An edge is a single allocated object whose half[0] is linked to the outgoing list of the tail and
 * half[1] to the incoming list of the head. Hence, a half-edge in an outgoing list is the edge itself,
 * and a half-edge in an incoming list is the second member of the array half[] of the edge.
 */

/* initialize a graph. */
void zGraphInit(zGraph *graph, bool directed, void (* node_destroy)(zGraphNode*), void (* edge_destroy)(zGraphEdge*))
{
  graph->directed = directed;
  graph->_node_destroy = node_destroy;
  graph->_edge_destroy = edge_destroy;
  zListInit( &graph->nodelist );
  zListInit( &graph->edgelist );
}

/* destroy a graph. */
void zGraphDestroy(zGraph *graph)
{
  while( !zListIsEmpty( &graph->edgelist ) )
    _zGraphDeleteEdge( graph, zListTail(&graph->edgelist) );
  while( !zListIsEmpty( &graph->nodelist ) )
    _zGraphDeleteNode( graph, zListTail(&graph->nodelist) );
}

/* add a node to a graph. */
zGraphNode *_zGraphAddNode(zGraph *graph, size_t size)
{
  zGraphNode *node;

  if( !( node = (zGraphNode *)zAlloc( char, size ) ) ){
    ZALLOCERROR();
    return NULL;
  }
  zListInit( &node->out );
  zListInit( &node->in );
  node->_work = NULL;
  zListInsertHead( &graph->nodelist, node );
  return node;
}

/* connect two nodes of a graph. */
zGraphEdge *_zGraphConnect(zGraph *graph, size_t size, zGraphNode *node1, zGraphNode *node2)
{
  zGraphEdge *edge;

  if( !( edge = (zGraphEdge *)zAlloc( char, size ) ) ){
    ZALLOCERROR();
    return NULL;
  }
  edge->half[0].data = node1;
  edge->half[1].data = node2;
  zListInsertHead( &node1->out, &edge->half[0] );
  zListInsertHead( &node2->in, &edge->half[1] );
  zListInsertHead( &graph->edgelist, edge );
  return edge;
}

/* delete an edge of a graph. */
void _zGraphDeleteEdge(zGraph *graph, zGraphEdge *edge)
{
  zListPurge( &edge->half[0].data->out, &edge->half[0] );
  zListPurge( &edge->half[1].data->in, &edge->half[1] );
  zListPurge( &graph->edgelist, edge );
  if( graph->_edge_destroy ) graph->_edge_destroy( edge );
  zFree( edge );
}

/* delete a node and edges connected to it from a graph. */
void _zGraphDeleteNode(zGraph *graph, zGraphNode *node)
{
  while( !zListIsEmpty( &node->out ) )
    _zGraphDeleteEdge( graph, zGraphOutEdge( zListTail(&node->out), zGraphEdge ) );
  while( !zListIsEmpty( &node->in ) )
    _zGraphDeleteEdge( graph, zGraphInEdge( zListTail(&node->in), zGraphEdge ) );
  zListPurge( &graph->nodelist, node );
  if( graph->_node_destroy ) graph->_node_destroy( node );
  zFree( node );
}

/* find an edge between two nodes of a graph. */
zGraphEdge *_zGraphFindEdge(zGraph *graph, zGraphNode *node1, zGraphNode *node2)
{
  zGraphHalf *half;

  zGraphNodeForEachOut( node1, half )
    if( zGraphOutNeighbor( half, zGraphNode ) == node2 ) return zGraphOutEdge( half, zGraphEdge );
  if( !graph->directed )
    zGraphNodeForEachIn( node1, half )
      if( zGraphInNeighbor( half, zGraphNode ) == node2 ) return zGraphInEdge( half, zGraphEdge );
  return NULL;
}
