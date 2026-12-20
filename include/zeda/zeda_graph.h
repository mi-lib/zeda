/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_graph.h
 * \brief generic graph structure.
 * \author Zhidao
 */

#ifndef __ZEDA_GRAPH_H__
#define __ZEDA_GRAPH_H__

#include <zeda/zeda_list.h>

__BEGIN_DECLS

/* ********************************************************** */
/*! \defgroup graph generic graph structure
 * \{ *//* ************************************************** */

ZDECL_STRUCT( zGraphNode );

/*! \struct zGraphHalf
 * \brief half-edge, which is a list cell linked to the list of outgoing or incoming edges of a node.
 *
 * The data of a half-edge is the node to which the half-edge belongs.
 */
ZEDA_DEF_LIST_CLASS( zGraphHalfList, zGraphHalf, zGraphNode* );

/*! \struct zGraphNode
 * \brief base class of nodes of a graph.
 *
 * \a out and \a in are lists of half-edges of outgoing and incoming edges of the node, respectively.
 * Both lists are used also for an undirected graph, where an edge is stored in the list \a out of
 * one end and in the list \a in of the other end.
 *
 * \a _work is a workspace for algorithms on graphs. Users should not touch it.
 */
ZDEF_DECLED_STRUCT( __ZEDA_CLASS_EXPORT, zGraphNode ){
  zGraphNode *prev, *next;
  zGraphHalfList out;
  zGraphHalfList in;
  void *_work;
};

/*! \struct zGraphEdge
 * \brief base class of edges of a graph.
 *
 * \a half[0] and \a half[1] are half-edges at the tail and the head of the edge, respectively.
 */
ZDEF_STRUCT( __ZEDA_CLASS_EXPORT, zGraphEdge ){
  zGraphHalf half[2]; /* has to be the first member */
  zGraphEdge *prev, *next;
};

ZDEF_STRUCT( __ZEDA_CLASS_EXPORT, zGraphNodeList ){ int size; zGraphNode root; };
ZDEF_STRUCT( __ZEDA_CLASS_EXPORT, zGraphEdgeList ){ int size; zGraphEdge root; };

/*! \struct zGraph
 * \brief graph.
 *
 * \a directed is the flag to be true for a directed graph and false for an undirected graph.
 * \a _node_destroy and \a _edge_destroy are functions called just before a node and an edge are
 * freed, respectively. They can be the null pointer.
 */
ZDEF_STRUCT( __ZEDA_CLASS_EXPORT, zGraph ){
  bool directed;
  void (* _node_destroy)(zGraphNode*);
  void (* _edge_destroy)(zGraphEdge*);
  zGraphNodeList nodelist;
  zGraphEdgeList edgelist;
#ifdef __cplusplus
  zGraph(bool _directed=false, void (* node_destroy)(zGraphNode*)=NULL, void (* edge_destroy)(zGraphEdge*)=NULL);
  zGraph(const zGraph &) = delete;
  zGraph &operator=(const zGraph &) = delete;
  ~zGraph();
  void init(bool _directed, void (* node_destroy)(zGraphNode*)=NULL, void (* edge_destroy)(zGraphEdge*)=NULL);
  void destroy();
  bool isDirected() const;
  int nodeNum() const;
  int edgeNum() const;
  void deleteNode(zGraphNode *node);
  void deleteEdge(zGraphEdge *edge);
  zGraphEdge *findEdge(zGraphNode *node1, zGraphNode *node2);
#endif /* __cplusplus */
};

/*! \def ZEDA_DEF_GRAPH_CLASS(node_t,edge_t,node_data_t,edge_data_t)
 * \brief define a node class and an edge class of a graph.
 *
 * ZEDA_DEF_GRAPH_CLASS() defines a node class \a node_t that has a data of the type \a node_data_t and
 * an edge class \a edge_t that has a data of the type \a edge_data_t. The data are accessed as the
 * member \a data. The functions and macros of graphs accept pointers to \a node_t and \a edge_t
 * as well as those to zGraphNode and zGraphEdge.
 *
 * In C++, nodes and edges are allocated without calling constructors. Hence, \a node_data_t and
 * \a edge_data_t have to be types without constructors.
 */
#ifdef __cplusplus
#define ZEDA_DEF_GRAPH_CLASS(node_t,edge_t,node_data_t,edge_data_t) \
struct edge_t; \
struct node_t{ \
  zGraphNode _base; \
  node_data_t data; \
  zGraphNode *base(){ return &_base; } \
  int outNum(){ return zGraphNodeOutNum( this ); } \
  int inNum(){ return zGraphNodeInNum( this ); } \
  int degree(){ return zGraphNodeDegree( this ); } \
  static node_t *add(zGraph *graph){ return zGraphAddNode( graph, node_t ); } \
  edge_t *connect(zGraph *graph, node_t *to); \
  edge_t *findEdge(zGraph *graph, node_t *to); \
}; \
struct edge_t{ \
  zGraphEdge _base; \
  edge_data_t data; \
  zGraphEdge *base(){ return &_base; } \
  node_t *tail(){ return zGraphEdgeTail( this, node_t ); } \
  node_t *head(){ return zGraphEdgeHead( this, node_t ); } \
  node_t *other(node_t *n){ return zGraphEdgeOther( this, n, node_t ); } \
}; \
inline edge_t *node_t::connect(zGraph *graph, node_t *to){ return zGraphConnect( graph, edge_t, this, to ); } \
inline edge_t *node_t::findEdge(zGraph *graph, node_t *to){ return zGraphFindEdge( graph, edge_t, this, to ); }
#else
#define ZEDA_DEF_GRAPH_CLASS(node_t,edge_t,node_data_t,edge_data_t) \
typedef struct{ zGraphNode _base; node_data_t data; } node_t; \
typedef struct{ zGraphEdge _base; edge_data_t data; } edge_t
#endif /* __cplusplus */

/*! \brief pointers to the base classes of a node and an edge. */
#define zGraphNodeBase(node) ( (zGraphNode *)(node) )
#define zGraphEdgeBase(edge) ( (zGraphEdge *)(edge) )

/*! \brief initialize a graph.
 *
 * zGraphInit() initializes a graph \a graph as an empty graph. \a directed is true for a directed
 * graph and false for an undirected graph. \a node_destroy and \a edge_destroy are called just before
 * a node and an edge are freed, respectively, to destroy the data of them. They can be the null pointer.
 * \return
 * zGraphInit() returns no value.
 */
__ZEDA_EXPORT void zGraphInit(zGraph *graph, bool directed, void (* node_destroy)(zGraphNode*), void (* edge_destroy)(zGraphEdge*));

/*! \brief destroy a graph.
 *
 * zGraphDestroy() deletes all edges and nodes of a graph \a graph. \a graph becomes an empty graph.
 * \return
 * zGraphDestroy() returns no value.
 */
__ZEDA_EXPORT void zGraphDestroy(zGraph *graph);

/*! \brief add a node to a graph.
 *
 * zGraphAddNode() adds a new node of the class \a node_t to a graph \a graph. The data of the node is
 * filled with zeros.
 * \return
 * zGraphAddNode() returns a pointer to the new node. If it fails to allocate memory, the null pointer
 * is returned.
 */
__ZEDA_EXPORT zGraphNode *_zGraphAddNode(zGraph *graph, size_t size);
#define zGraphAddNode(graph,node_t) ( (node_t *)_zGraphAddNode( graph, sizeof(node_t) ) )

/*! \brief connect two nodes of a graph.
 *
 * zGraphConnect() adds a new edge of the class \a edge_t from a node \a node1 to another node \a node2
 * to a graph \a graph. \a node1 and \a node2 can be the same node (self-loop). The data of the edge
 * is filled with zeros.
 * \return
 * zGraphConnect() returns a pointer to the new edge. If it fails to allocate memory, the null pointer
 * is returned.
 */
__ZEDA_EXPORT zGraphEdge *_zGraphConnect(zGraph *graph, size_t size, zGraphNode *node1, zGraphNode *node2);
#define zGraphConnect(graph,edge_t,node1,node2) \
  ( (edge_t *)_zGraphConnect( graph, sizeof(edge_t), zGraphNodeBase(node1), zGraphNodeBase(node2) ) )

/*! \brief delete an edge and a node of a graph.
 *
 * zGraphDeleteEdge() deletes an edge \a edge from a graph \a graph.
 *
 * zGraphDeleteNode() deletes a node \a node and all edges connected to it from a graph \a graph.
 * \return
 * zGraphDeleteEdge() and zGraphDeleteNode() return no values.
 */
__ZEDA_EXPORT void _zGraphDeleteEdge(zGraph *graph, zGraphEdge *edge);
__ZEDA_EXPORT void _zGraphDeleteNode(zGraph *graph, zGraphNode *node);
#define zGraphDeleteEdge(graph,edge) _zGraphDeleteEdge( graph, zGraphEdgeBase(edge) )
#define zGraphDeleteNode(graph,node) _zGraphDeleteNode( graph, zGraphNodeBase(node) )

/*! \brief find an edge between two nodes of a graph.
 *
 * zGraphFindEdge() finds an edge from a node \a node1 to another node \a node2 of a graph \a graph.
 * For an undirected graph, an edge from \a node2 to \a node1 is also found.
 * \return
 * zGraphFindEdge() returns a pointer to the edge found as a pointer to \a edge_t. If no edge is found,
 * the null pointer is returned.
 */
__ZEDA_EXPORT zGraphEdge *_zGraphFindEdge(zGraph *graph, zGraphNode *node1, zGraphNode *node2);
#define zGraphFindEdge(graph,edge_t,node1,node2) \
  ( (edge_t *)_zGraphFindEdge( graph, zGraphNodeBase(node1), zGraphNodeBase(node2) ) )

/*! \brief numbers of nodes and edges of a graph. */
#define zGraphNodeNum(graph) zListSize( &(graph)->nodelist )
#define zGraphEdgeNum(graph) zListSize( &(graph)->edgelist )

/*! \brief iterate nodes and edges of a graph.
 *
 * zGraphForEachNode() iterates all nodes of a graph \a graph, where \a node is a pointer to \a node_t.
 * zGraphForEachEdge() iterates all edges of a graph \a graph, where \a edge is a pointer to \a edge_t.
 * The current node and edge must not be deleted in the loops.
 *
 * zGraphSafeForEachNode() and zGraphSafeForEachEdge() do the same with zGraphForEachNode() and
 * zGraphForEachEdge(), respectively, except that the current node and edge can be deleted in the loops.
 * \a nx is a pointer to zGraphNode and zGraphEdge, respectively, which keeps the next one.
 * Nodes and edges other than the current ones must not be deleted in the loops.
 */
#define _zGraphListCell(list,cell,type) ( (cell) == zListRoot(list) ? NULL : (type *)(cell) )
#define zGraphForEachNode(graph,node_t,node) \
  for( (node)=_zGraphListCell( &(graph)->nodelist, zListTail(&(graph)->nodelist), node_t ); (node); \
       (node)=_zGraphListCell( &(graph)->nodelist, zGraphNodeBase(node)->next, node_t ) )
#define zGraphForEachEdge(graph,edge_t,edge) \
  for( (edge)=_zGraphListCell( &(graph)->edgelist, zListTail(&(graph)->edgelist), edge_t ); (edge); \
       (edge)=_zGraphListCell( &(graph)->edgelist, zGraphEdgeBase(edge)->next, edge_t ) )
#define zGraphSafeForEachNode(graph,node_t,node,nx) \
  for( (nx)=zListTail(&(graph)->nodelist); \
       ( (node)=_zGraphListCell( &(graph)->nodelist, nx, node_t ) ) && ( (nx)=zGraphNodeBase(node)->next, 1 ); )
#define zGraphSafeForEachEdge(graph,edge_t,edge,nx) \
  for( (nx)=zListTail(&(graph)->edgelist); \
       ( (edge)=_zGraphListCell( &(graph)->edgelist, nx, edge_t ) ) && ( (nx)=zGraphEdgeBase(edge)->next, 1 ); )

/*! \brief end nodes of an edge.
 *
 * zGraphEdgeTail() and zGraphEdgeHead() are the tail and the head of an edge \a edge, respectively,
 * as pointers to \a node_t.
 * zGraphEdgeOther() is the end of an edge \a edge opposite to a node \a n.
 */
#define zGraphEdgeTail(edge,node_t) ( (node_t *)zGraphEdgeBase(edge)->half[0].data )
#define zGraphEdgeHead(edge,node_t) ( (node_t *)zGraphEdgeBase(edge)->half[1].data )
#define zGraphEdgeOther(edge,n,node_t) \
  ( (node_t *)( zGraphEdgeBase(edge)->half[0].data == zGraphNodeBase(n) ? zGraphEdgeBase(edge)->half[1].data : zGraphEdgeBase(edge)->half[0].data ) )

/*! \brief numbers of edges connected to a node.
 *
 * zGraphNodeOutNum() and zGraphNodeInNum() are the numbers of outgoing and incoming edges of a node
 * \a node, respectively. zGraphNodeDegree() is the sum of them, where a self-loop is counted twice.
 */
#define zGraphNodeOutNum(node) zListSize( &zGraphNodeBase(node)->out )
#define zGraphNodeInNum(node)  zListSize( &zGraphNodeBase(node)->in )
#define zGraphNodeDegree(node) ( zGraphNodeOutNum(node) + zGraphNodeInNum(node) )

/*! \brief iterate edges connected to a node.
 *
 * zGraphNodeForEachOut() and zGraphNodeForEachIn() iterate half-edges of outgoing and incoming edges
 * of a node \a node, respectively, where \a half is a pointer to zGraphHalf.
 * For an undirected graph, both have to be used to iterate all edges connected to the node.
 *
 * zGraphOutEdge() and zGraphOutNeighbor() are the edge and the opposite end of a half-edge \a half
 * iterated by zGraphNodeForEachOut() as pointers to \a edge_t and \a node_t, respectively.
 * zGraphInEdge() and zGraphInNeighbor() are those of a half-edge iterated by zGraphNodeForEachIn().
 * They must not be mixed up.
 */
#define zGraphNodeForEachOut(node,half) zListForEach( &zGraphNodeBase(node)->out, half )
#define zGraphNodeForEachIn(node,half)  zListForEach( &zGraphNodeBase(node)->in, half )
#define zGraphOutEdge(half,edge_t) ( (edge_t *)(half) )
#define zGraphInEdge(half,edge_t)  ( (edge_t *)( (half) - 1 ) )
#define zGraphOutNeighbor(half,node_t) ( (node_t *)(half)[1].data )
#define zGraphInNeighbor(half,node_t)  ( (node_t *)(half)[-1].data )

/*! \} */

__END_DECLS

#ifdef __cplusplus
inline zGraph::zGraph(bool _directed, void (* node_destroy)(zGraphNode*), void (* edge_destroy)(zGraphEdge*)){
  zGraphInit( this, _directed, node_destroy, edge_destroy );
}
inline zGraph::~zGraph(){ zGraphDestroy( this ); }
inline void zGraph::init(bool _directed, void (* node_destroy)(zGraphNode*), void (* edge_destroy)(zGraphEdge*)){
  zGraphDestroy( this );
  zGraphInit( this, _directed, node_destroy, edge_destroy );
}
inline void zGraph::destroy(){ zGraphDestroy( this ); }
inline bool zGraph::isDirected() const { return directed; }
inline int zGraph::nodeNum() const { return zGraphNodeNum( this ); }
inline int zGraph::edgeNum() const { return zGraphEdgeNum( this ); }
inline void zGraph::deleteNode(zGraphNode *node){ _zGraphDeleteNode( this, node ); }
inline void zGraph::deleteEdge(zGraphEdge *edge){ _zGraphDeleteEdge( this, edge ); }
inline zGraphEdge *zGraph::findEdge(zGraphNode *node1, zGraphNode *node2){ return _zGraphFindEdge( this, node1, node2 ); }
#endif /* __cplusplus */

#endif /* __ZEDA_GRAPH_H__ */
