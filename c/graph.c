#include "problems.h"

#include <stdlib.h>

struct Edge {
    size_t to;
    struct Edge *next;
};

struct Graph {
    size_t nodes;
    struct Edge **edges;
};

struct Graph *graph_create(size_t nodes) {
    struct Graph *graph = malloc(sizeof *graph);
    if (graph == NULL) {
        return NULL;
    }
    graph->nodes = nodes;
    graph->edges = calloc(nodes ? nodes : 1, sizeof *graph->edges);
    if (graph->edges == NULL) {
        free(graph);
        return NULL;
    }
    return graph;
}

bool graph_add_edge(struct Graph *graph, size_t from, size_t to) {
    if (from >= graph->nodes || to >= graph->nodes) {
        return false;
    }
    struct Edge *edge = malloc(sizeof *edge);
    if (edge == NULL) {
        return false;
    }
    edge->to = to;
    edge->next = graph->edges[from];
    graph->edges[from] = edge;
    return true;
}

static bool visit(const struct Graph *graph, size_t node, size_t goal, bool *seen) {
    if (node == goal) {
        return true;
    }
    seen[node] = true;
    for (const struct Edge *e = graph->edges[node]; e != NULL; e = e->next) {
        if (!seen[e->to] && visit(graph, e->to, goal, seen)) {
            return true;
        }
    }
    return false;
}

bool graph_has_path(const struct Graph *graph, size_t from, size_t to) {
    if (from >= graph->nodes || to >= graph->nodes) {
        return false;
    }
    bool *seen = calloc(graph->nodes, sizeof *seen);
    if (seen == NULL) {
        return false;
    }
    bool found = visit(graph, from, to, seen);
    free(seen);
    return found;
}

void graph_free(struct Graph *graph) {
    if (graph == NULL) {
        return;
    }
    for (size_t i = 0; i < graph->nodes; i++) {
        struct Edge *edge = graph->edges[i];
        while (edge != NULL) {
            struct Edge *next = edge->next;
            free(edge);
            edge = next;
        }
    }
    free(graph->edges);
    free(graph);
}
