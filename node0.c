/* -----------------------------------------------------------------------
   node0.c  –  Distance-Vector Routing, Node 0
   Neighbors: 1 (cost 1), 2 (cost 3), 3 (cost 7)
   ----------------------------------------------------------------------- */

extern struct rtpkt;          /* defined by the emulator */
extern void tolayer2(struct rtpkt);

#define INFINITY 999

struct distance_table {
    int costs[4][4];   /* dt[dest][via-neighbor] */
} dt0;

/* direct link costs from node 0 */
int directcost0[4] = {0, 1, 3, 7};   /* to nodes 0,1,2,3 */
int neighbors0[3]  = {1, 2, 3};

/* ---- helper: send current minimum costs to all neighbors ------------- */
void send_updates0() {
    struct rtpkt pkt;
    int dest, via, min, n;

    pkt.sourceid = 0;

    for (n = 0; n < 3; n++) {
        pkt.destid = neighbors0[n];

        /* build mincost vector */
        for (dest = 0; dest < 4; dest++) {
            min = INFINITY;
            for (via = 0; via < 4; via++) {
                if (dt0.costs[dest][via] < min)
                    min = dt0.costs[dest][via];
            }
            pkt.mincost[dest] = min;
        }

        tolayer2(pkt);
    }
}

/* ---- rtinit0 --------------------------------------------------------- */
void rtinit0() {
    int i, j;

    /* initialize all entries to INFINITY */
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            dt0.costs[i][j] = INFINITY;

    /* cost to reach each dest via the direct link to that dest */
    dt0.costs[0][0] = 0;   /* self */
    dt0.costs[1][1] = 1;   /* dest 1 via link to 1 */
    dt0.costs[2][2] = 3;   /* dest 2 via link to 2 */
    dt0.costs[3][3] = 7;   /* dest 3 via link to 3 */

    printf("rtinit0: distance table initialized\n");

    /* send initial cost vector to all directly connected neighbors */
    send_updates0();
}

/* ---- rtupdate0 ------------------------------------------------------- */
void rtupdate0(struct rtpkt *rcvdpkt) {
    int src  = rcvdpkt->sourceid;  /* which neighbor sent this */
    int dest, old_min, new_min, via, changed = 0;

    printf("rtupdate0: received update from node %d\n", src);

    /* Bellman-Ford: for each destination, update cost via 'src' */
    for (dest = 0; dest < 4; dest++) {
        int new_cost = directcost0[src] + rcvdpkt->mincost[dest];

        if (new_cost < dt0.costs[dest][src]) {

            /* compute old minimum before update */
            old_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt0.costs[dest][via] < old_min)
                    old_min = dt0.costs[dest][via];

            /* apply update */
            dt0.costs[dest][src] = new_cost;

            /* compute new minimum after update */
            new_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt0.costs[dest][via] < new_min)
                    new_min = dt0.costs[dest][via];

            if (new_min < old_min)
                changed = 1;
        }
    }

    /* only propagate if our minimum costs actually improved */
    if (changed) {
        printf("rtupdate0: costs changed, sending updates\n");
        send_updates0();
    }
}

/* ---- optional: print distance table ---------------------------------- */
void printdt0(struct distance_table *dtptr) {
    printf("                via\n");
    printf("   D0 |    1     2    3 \n");
    printf("  ----|----------------\n");
    printf("     1|  %3d   %3d   %3d\n", dtptr->costs[1][1], dtptr->costs[1][2], dtptr->costs[1][3]);
    printf("dest 2|  %3d   %3d   %3d\n", dtptr->costs[2][1], dtptr->costs[2][2], dtptr->costs[2][3]);
    printf("     3|  %3d   %3d   %3d\n", dtptr->costs[3][1], dtptr->costs[3][2], dtptr->costs[3][3]);
}