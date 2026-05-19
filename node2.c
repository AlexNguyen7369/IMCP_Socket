/* -----------------------------------------------------------------------
   node2.c  –  Distance-Vector Routing, Node 2
   Neighbors: 0 (cost 3), 1 (cost 1), 3 (cost 2)
   ----------------------------------------------------------------------- */

#define INFINITY 999

struct distance_table {
    int costs[4][4];
} dt2;

int directcost2[4] = {3, 1, 0, 2};   /* to nodes 0,1,2,3 */
int neighbors2[3]  = {0, 1, 3};

void send_updates2() {
    struct rtpkt pkt;
    int dest, via, min, n;

    pkt.sourceid = 2;

    for (n = 0; n < 3; n++) {
        pkt.destid = neighbors2[n];

        for (dest = 0; dest < 4; dest++) {
            min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt2.costs[dest][via] < min)
                    min = dt2.costs[dest][via];
            pkt.mincost[dest] = min;
        }

        tolayer2(pkt);
    }
}

void rtinit2() {
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            dt2.costs[i][j] = INFINITY;

    dt2.costs[0][0] = 3;   /* dest 0 via link to 0 */
    dt2.costs[1][1] = 1;   /* dest 1 via link to 1 */
    dt2.costs[2][2] = 0;   /* self */
    dt2.costs[3][3] = 2;   /* dest 3 via link to 3 */

    printf("rtinit2: distance table initialized\n");
    send_updates2();
}

void rtupdate2(struct rtpkt *rcvdpkt) {
    int src  = rcvdpkt->sourceid;
    int dest, old_min, new_min, via, changed = 0;

    printf("rtupdate2: received update from node %d\n", src);

    for (dest = 0; dest < 4; dest++) {
        int new_cost = directcost2[src] + rcvdpkt->mincost[dest];

        if (new_cost < dt2.costs[dest][src]) {

            old_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt2.costs[dest][via] < old_min)
                    old_min = dt2.costs[dest][via];

            dt2.costs[dest][src] = new_cost;

            new_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt2.costs[dest][via] < new_min)
                    new_min = dt2.costs[dest][via];

            if (new_min < old_min)
                changed = 1;
        }
    }

    if (changed) {
        printf("rtupdate2: costs changed, sending updates\n");
        send_updates2();
    }
}

void printdt2(struct distance_table *dtptr) {
    printf("                via\n");
    printf("   D2 |    0     1     3 \n");
    printf("  ----|----------------\n");
    printf("     0|  %3d   %3d   %3d\n", dtptr->costs[0][0], dtptr->costs[0][1], dtptr->costs[0][3]);
    printf("dest 1|  %3d   %3d   %3d\n", dtptr->costs[1][0], dtptr->costs[1][1], dtptr->costs[1][3]);
    printf("     3|  %3d   %3d   %3d\n", dtptr->costs[3][0], dtptr->costs[3][1], dtptr->costs[3][3]);
}