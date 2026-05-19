/* -----------------------------------------------------------------------
   node1.c  –  Distance-Vector Routing, Node 1
   Neighbors: 0 (cost 1), 2 (cost 1)
   ----------------------------------------------------------------------- */

#define INFINITY 999

struct distance_table {
    int costs[4][4];
} dt1;

int directcost1[4] = {1, 0, 1, INFINITY};  /* to nodes 0,1,2,3 */
int neighbors1[2]  = {0, 2};

void send_updates1() {
    struct rtpkt pkt;
    int dest, via, min, n;

    pkt.sourceid = 1;

    for (n = 0; n < 2; n++) {
        pkt.destid = neighbors1[n];

        for (dest = 0; dest < 4; dest++) {
            min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt1.costs[dest][via] < min)
                    min = dt1.costs[dest][via];
            pkt.mincost[dest] = min;
        }

        tolayer2(pkt);
    }
}

void rtinit1() {
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            dt1.costs[i][j] = INFINITY;

    dt1.costs[0][0] = 1;   /* dest 0 via link to 0 */
    dt1.costs[1][1] = 0;   /* self */
    dt1.costs[2][2] = 1;   /* dest 2 via link to 2 */
    /* dest 3: no direct link, stays INFINITY */

    printf("rtinit1: distance table initialized\n");
    send_updates1();
}

void rtupdate1(struct rtpkt *rcvdpkt) {
    int src  = rcvdpkt->sourceid;
    int dest, old_min, new_min, via, changed = 0;

    printf("rtupdate1: received update from node %d\n", src);

    for (dest = 0; dest < 4; dest++) {
        int new_cost = directcost1[src] + rcvdpkt->mincost[dest];

        if (new_cost < dt1.costs[dest][src]) {

            old_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt1.costs[dest][via] < old_min)
                    old_min = dt1.costs[dest][via];

            dt1.costs[dest][src] = new_cost;

            new_min = INFINITY;
            for (via = 0; via < 4; via++)
                if (dt1.costs[dest][via] < new_min)
                    new_min = dt1.costs[dest][via];

            if (new_min < old_min)
                changed = 1;
        }
    }

    if (changed) {
        printf("rtupdate1: costs changed, sending updates\n");
        send_updates1();
    }
}

void printdt1(struct distance_table *dtptr) {
    printf("                via\n");
    printf("   D1 |    0     2 \n");
    printf("  ----|------------\n");
    printf("     0|  %3d   %3d\n", dtptr->costs[0][0], dtptr->costs[0][2]);
    printf("dest 2|  %3d   %3d\n", dtptr->costs[2][0], dtptr->costs[2][2]);
    printf("     3|  %3d   %3d\n", dtptr->costs[3][0], dtptr->costs[3][2]);
}