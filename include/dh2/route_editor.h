#ifndef DH2_ROUTE_EDITOR_H
#define DH2_ROUTE_EDITOR_H

#include "types.h"
#include "task.h"

/* Data of the task gTaskPtrs[4], the route editor (debug). */
typedef struct {
    s16 active;
    s16 column;
    s16 menuRow;
    s16 routeRow;
    s16 menuTop;
    s16 scroll;
    s16 route;
    s16 menuPage;
    s16 level;
    s16 levelPart;
    s16 mode;
    s16 file;
    s16 verifyState;
    s16 nameCol;
    s16 firstRoute;
    s16 lastRoute;
} RouteEditor;

#endif /* DH2_ROUTE_EDITOR_H */
