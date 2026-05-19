/* -----------------------------------------------------------------------
   node3.c  –  Distance-Vector Routing, Node 3
   Neighbors: 0 (cost 7), 2 (cost 2)
   ----------------------------------------------------------------------- */

#define INFINITY 999

struct distance_table {
    int costs[4][4];
} dt3;

int directcost3[4] = {7, INFINITY, 2, 0};  /* to nodes 0,1,2,3 */
int neighbors3[2]  = {0, 2};

void send_updates3() {
    struct rtpkt pkt;
    int dest, via, min, n;

    pkt.sourceid = 3;

    for (n = 0; n < 2; n++) {
        pkt.destid = neighbors3[n];

        for (dest = 0; dest < 4; dest++) {
            min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt3.costs[dest][via] < min)
                    min = dt3.costs[dest][via];
            pkt.mincost[dest] = min;
        }

        tolayer2(pkt);
    }
}

void rtinit3() {
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            dt3.costs[i][j] = INFINITY;

    dt3.costs[0][0] = 7;   /* dest 0 via link to 0 */
    /* dest 1: no direct link, stays INFINITY */
    dt3.costs[2][2] = 2;   /* dest 2 via link to 2 */
    dt3.costs[3][3] = 0;   /* self */

    printf("rtinit3: distance table initialized\n");
    send_updates3();
}

void rtupdate3(struct rtpkt *rcvdpkt) {
    int src  = rcvdpkt->sourceid;
    int dest, old_min, new_min, via, changed = 0;

    printf("rtupdate3: received update from node %d\n", src);

    for (dest = 0; dest < 4; dest++) {
        int new_cost = directcost3[src] + rcvdpkt->mincost[dest];

        if (new_cost < dt3.costs[dest][src]) {

            old_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt3.costs[dest][via] < old_min)
                    old_min = dt3.costs[dest][via];

            dt3.costs[dest][src] = new_cost;

            new_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt3.costs[dest][via] < new_min)
                    new_min = dt3.costs[dest][via];

            if (new_min < old_min)
                changed = 1;
        }
    }

    if (changed) {
        printf("rtupdate3: costs changed, sending updates\n");
        send_updates3();
    }
}

void printdt3(struct distance_table *dtptr) {
    printf("                via\n");
    printf("   D3 |    0     2 \n");
    printf("  ----|------------\n");
    printf("     0|  %3d   %3d\n", dtptr->costs[0][0], dtptr->costs[0][2]);
    printf("dest 1|  %3d   %3d\n", dtptr->costs[1][0], dtptr->costs[1][2]);
    printf("     2|  %3d   %3d\n", dtptr->costs[2][0], dtptr->costs[2][2]);
}