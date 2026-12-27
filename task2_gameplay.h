// -------- taxi movement --------
void tryMovePlayer(int dr, int dc) {
    lastTaxiTick = tick;
    int nr = taxiR + dr;
    int nc = taxiC + dc;
    if (nr < 0 || nr >= N || nc < 0 || nc >= N) return;

    if (board[nr][nc] == 1) {
        return;   // building, can not enter
    }

    if (board[nr][nc] == 2 || board[nr][nc] == 3) {
        // hit a tree or a box
        if (taxiColor == 0) score -= 2;
        else score -= 4;
        return;
    }

    if (carAt(nr, nc) != -1) {
        // hit another car
        if (taxiColor == 0) score -= 3;
        else score -= 2;
        return;
    }

    if (waitingPassengerAt(nr, nc) != -1) {
        // hit a person
        score -= 5;
        return;
    }

    taxiR = nr;
    taxiC = nc;
    totalMoves++;
    checkOvertake(dr, dc);

    // if the player drives into the destination while carrying, still use space to drop
}

void checkOvertake(int dr, int dc) {
    if (overtakeCool > 0) return;
    bool sawCar = false;
    // check cars in the lane next to the taxi (taxi just passed them)
    if (dc != 0) {
        for (int i = 0; i < carCount; i++) {
            if (cars[i].c == taxiC && (cars[i].r == taxiR - 1 || cars[i].r == taxiR + 1))
                sawCar = true;
        }
    } else {
        for (int i = 0; i < carCount; i++) {
            if (cars[i].r == taxiR && (cars[i].c == taxiC - 1 || cars[i].c == taxiC + 1))
                sawCar = true;
        }
    }
    if (sawCar) {
        score += 1;   // 1 bonus point for overtake
        overtakeCool = 20;
    }
}

// -------- pickup and drop --------
bool pickupPassenger() {
    if (carriedIndex != -1) return false;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int pr = taxiR + dr[d];
        int pc = taxiC + dc[d];
        int idx = waitingPassengerAt(pr, pc);
        if (idx != -1) {
            pass[idx].waiting = false;
            carriedIndex = idx;
            // make destination, not same as pickup and not an obstacle/building
            int tries = 0;
            while (tries < 1000) {
                tries++;
                int rr = rand() % N;
                int cc = rand() % N;
                if (board[rr][cc] != 0) continue;
                if (rr == pass[idx].r && cc == pass[idx].c) continue; // not same as pickup
                pass[idx].dr = rr;
                pass[idx].dc = cc;
                break;
            }
            // keep at least 3 waiting passengers on the board
            if (countWaiting() < 3) spawnPassenger();
            return true;
        }
    }
    return false;
}

void dropPassenger() {
    if (carriedIndex == -1) return;
    int idx = carriedIndex;
    if (taxiR == pass[idx].dr && taxiC == pass[idx].dc) {
        score += 10;
        dropped++;
        pass[idx].active = false;
        pass[idx].waiting = false;
        carriedIndex = -1;

        // every 2 drops, add a car and make cars faster
        if (dropped % 2 == 0) {
            addCar();
            if (carDelay > 3) carDelay--;
            cout << "speed up! carDelay = " << carDelay << ", cars = " << carCount << endl;
        }
    }
}

// -------- other cars --------
void moveCars() {
    for (int i = 0; i < carCount; i++) {
        Car* c = &cars[i];     // pointer to car
        c->moveCount++;
        if (c->moveCount < carDelay) continue;
        c->moveCount = 0;

        bool moved = false;
        // try current direction first
        int nr = c->r + c->dr;
        int nc = c->c + c->dc;
        if (canCarGo(nr, nc, i)) {
            c->r = nr; c->c = nc; moved = true;
        }
        if (!moved) {
            // pick a new random direction, cars must keep moving
            for (int t = 0; t < 8; t++) {
                int d = rand() % 4;
                int drr = 0, dcc = 0;
                if (d == 0) drr = -1;
                else if (d == 1) drr = 1;
                else if (d == 2) dcc = -1;
                else dcc = 1;
                if (canCarGo(c->r + drr, c->c + dcc, i)) {
                    c->dr = drr; c->dc = dcc;
                    c->r += drr; c->c += dcc;
                    moved = true;
                    break;
                }
            }
        }
    }
}

bool canCarGo(int r, int c, int self) {
    if (r < 0 || r >= N || c < 0 || c >= N) return false;
    if (board[r][c] != 0) return false;
    if (r == taxiR && c == taxiC) return false;
    if (waitingPassengerAt(r, c) != -1) return false;
    for (int i = 0; i < carCount; i++) {
        if (i == self) continue;
        if (cars[i].r == r && cars[i].c == c) return false;
    }
    return true;
}

// -------- AUTO mode BFS (bonus) --------
int findAutoStep(int &sr, int &sc) {
    bool target[N][N];
    bool vis[N][N];
    int prevR[N][N], prevC[N][N];
    int qR[400], qC[400];
    int r, c, i;

    for (r = 0; r < N; r++) {
        for (c = 0; c < N; c++) {
            target[r][c] = false;
            vis[r][c] = false;
            prevR[r][c] = -1;
            prevC[r][c] = -1;
        }
    }

    if (carriedIndex != -1) {
        target[pass[carriedIndex].dr][pass[carriedIndex].dc] = true;
    } else {
        // target is any road cell next to a waiting passenger
        for (i = 0; i < MAXPASS; i++) {
            if (pass[i].active && pass[i].waiting) {
                int dr[4] = {-1, 1, 0, 0};
                int dc[4] = {0, 0, -1, 1};
                for (int d = 0; d < 4; d++) {
                    int rr = pass[i].r + dr[d];
                    int cc = pass[i].c + dc[d];
                    if (rr < 0 || rr >= N || cc < 0 || cc >= N) continue;
                    if (board[rr][cc] != 0) continue;
                    target[rr][cc] = true;
                }
            }
        }
    }

    int head = 0, tail = 0;
    qR[tail] = taxiR; qC[tail] = taxiC; tail++;
    vis[taxiR][taxiC] = true;
    int foundR = -1, foundC = -1;

    int bdr[4] = {-1, 1, 0, 0};
    int bdc[4] = {0, 0, -1, 1};
    while (head < tail) {
        r = qR[head]; c = qC[head]; head++;
        if (target[r][c] && !(r == taxiR && c == taxiC)) {
            foundR = r; foundC = c;
            break;
        }
        for (int d = 0; d < 4; d++) {
            int nr = r + bdr[d];
            int nc = c + bdc[d];
            if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
            if (vis[nr][nc]) continue;
            if (board[nr][nc] != 0) continue;
            if (carAt(nr, nc) != -1) continue;
            if (waitingPassengerAt(nr, nc) != -1) continue;
            vis[nr][nc] = true;
            prevR[nr][nc] = r;
            prevC[nr][nc] = c;
            qR[tail] = nr; qC[tail] = nc; tail++;
        }
    }

    if (foundR == -1) return 0;

    // go back from target to taxi to find the first step
    int cr = foundR, cc = foundC;
    while (true) {
        int pr = prevR[cr][cc];
        int pc = prevC[cr][cc];
        if (pr == taxiR && pc == taxiC) break;
        if (pr < 0 || pc < 0) return 0;
        cr = pr; cc = pc;
    }
    sr = cr - taxiR;
    sc = cc - taxiC;
    return 1;
}

