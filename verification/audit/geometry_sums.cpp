// The guide's own count of the forbidden structure in the grid {0..n-1}^3 (30 Nov 2026), to compare with the
// two sums the first agent's program prints ("b3sum", "b4sum"). Written from the linear equations of a centre
// (Cramer's rule), not from the closed formulas the agents use.
//   b3sum = sum over non-collinear triples a<b<c of the number of further grid points on their circle
//   b4sum = sum over non-coplanar quadruples a<b<c<d of the number of further grid points on their sphere
// usage: geometry_sums N        (N <= 6)
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
typedef long long I;
struct V { I x, y, z; };
static I det3(const I m[3][3]) {
  return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
       + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}
// Solve M c = r; returns D = det M and the numerators (c = num / D). D = 0 when singular.
static I solve(const I m[3][3], const I r[3], I num[3]) {
  I D = det3(m);
  for (int k = 0; k < 3; k++) {
    I t[3][3];
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) t[i][j] = (j == k) ? r[i] : m[i][j];
    num[k] = det3(t);
  }
  return D;
}
int main(int argc, char **argv) {
  int n = atoi(argv[1]);
  std::vector<V> p;
  for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) for (int z = 0; z < n; z++) p.push_back({x, y, z});
  int N = p.size();
  std::vector<I> sq(N);
  for (int i = 0; i < N; i++) sq[i] = p[i].x * p[i].x + p[i].y * p[i].y + p[i].z * p[i].z;
  unsigned long long b3 = 0, b4 = 0, tri = 0, quad = 0;
  for (int a = 0; a < N; a++) for (int b = a + 1; b < N; b++) for (int c = b + 1; c < N; c++) {
    V u = {p[b].x - p[a].x, p[b].y - p[a].y, p[b].z - p[a].z}, v = {p[c].x - p[a].x, p[c].y - p[a].y, p[c].z - p[a].z};
    V w = {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};
    if (!w.x && !w.y && !w.z) continue;                       // collinear
    tri++;
    // centre of the circle: equidistant from a, b, c and in their plane
    I m[3][3] = {{2 * u.x, 2 * u.y, 2 * u.z}, {2 * v.x, 2 * v.y, 2 * v.z}, {w.x, w.y, w.z}};
    I r[3] = {sq[b] - sq[a], sq[c] - sq[a], w.x * p[a].x + w.y * p[a].y + w.z * p[a].z}, num[3];
    I D = solve(m, r, num);
    if (!D) { fprintf(stderr, "singular circle system\n"); return 1; }
    // |D x - num|^2 is D^2 times the squared distance of x from the centre
    auto dist = [&](int i) { I dx = D * p[i].x - num[0], dy = D * p[i].y - num[1], dz = D * p[i].z - num[2]; return dx * dx + dy * dy + dz * dz; };
    I R = dist(a);
    for (int e = 0; e < N; e++) {
      if (e == a || e == b || e == c) continue;
      if (w.x * (p[e].x - p[a].x) + w.y * (p[e].y - p[a].y) + w.z * (p[e].z - p[a].z)) continue;   // not in the plane
      if (dist(e) == R) b3++;
    }
    for (int d = c + 1; d < N; d++) {
      V t = {p[d].x - p[a].x, p[d].y - p[a].y, p[d].z - p[a].z};
      if (w.x * t.x + w.y * t.y + w.z * t.z == 0) continue;   // coplanar
      quad++;
      I m4[3][3] = {{2 * u.x, 2 * u.y, 2 * u.z}, {2 * v.x, 2 * v.y, 2 * v.z}, {2 * t.x, 2 * t.y, 2 * t.z}};
      I r4[3] = {sq[b] - sq[a], sq[c] - sq[a], sq[d] - sq[a]}, n4[3];
      I D4 = solve(m4, r4, n4);
      auto dist4 = [&](int i) { I dx = D4 * p[i].x - n4[0], dy = D4 * p[i].y - n4[1], dz = D4 * p[i].z - n4[2]; return dx * dx + dy * dy + dz * dz; };
      I R4 = dist4(a);
      for (int e = 0; e < N; e++) if (e != a && e != b && e != c && e != d && dist4(e) == R4) b4++;
    }
  }
  printf("n %d: non-collinear triples %llu, non-coplanar quadruples %llu, b3sum %llu, b4sum %llu\n", n, tri, quad, b3, b4);
}
