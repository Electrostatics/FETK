#include <gamer/biom.h>
#include <cstdio>
#include <cstring>

static bool matches_molecular_fixture(SurfaceMesh* mesh, char* path)
{
  FILE* file = std::fopen(path, "r");
  if (!file)
    return false;
  unsigned int nv, nf, edges;
  bool ok = std::fscanf(file, "OFF %u %u %u", &nv, &nf, &edges) == 3 &&
            nv == 19611 && nf == 39214 && mesh->nv == nv && mesh->nf == nf &&
            !mesh->face_markers;
  for (unsigned int i = 0; ok && i < nv; ++i) {
    float x, y, z;
    const FLTVECT& v = mesh->vertex[i];
    ok = std::fscanf(file, "%f %f %f", &x, &y, &z) == 3 &&
         v.x == x && v.y == y && v.z == z;
  }
  for (unsigned int i = 0; ok && i < nf; ++i) {
    int arity, a, b, c;
    const INT3VECT& f = mesh->face[i];
    ok = std::fscanf(file, "%d %d %d %d", &arity, &a, &b, &c) == 4 &&
         arity == 3 && f.a == a && f.b == b && f.c == c;
  }
  std::fclose(file);
  if (!ok)
    return false;

  SurfaceMesh_createNeighborlist(mesh);
  unsigned int entries = 0;
  for (unsigned int i = 0; i < nv; ++i) {
    const NPNT3* first = mesh->neighbor_list[i];
    if (!first)
      return false;
    for (const NPNT3* p = first; p; p = p->next) {
      if (p->b != (p->next ? p->next : first)->a || ++entries > 3 * nf)
        return false;
    }
  }
  return entries == 3 * nf;
}

static bool has_pair_boundary(const SurfaceMesh* mesh)
{
  if (mesh->nv != 5 || mesh->nf != 6)
    return false;
  // The shared triangle (0,1,2) is internal. Each apex contributes three faces.
  unsigned int seen[32] = {};
  for (unsigned int i = 0; i < mesh->nf; ++i) {
    const INT3VECT& f = mesh->face[i];
    if ((unsigned)f.a >= 5 || (unsigned)f.b >= 5 || (unsigned)f.c >= 5)
      return false;
    ++seen[(1 << f.a) | (1 << f.b) | (1 << f.c)];
  }
  for (int apex = 3; apex <= 4; ++apex)
    for (int omitted = 0; omitted < 3; ++omitted)
      if (seen[(1 << apex) | (7 ^ (1 << omitted))] != 1)
        return false;
  return true;
}

int main(int argc, char** argv)
{
  if (argc != 3)
    return 2;
  SurfaceMesh* mesh = SurfaceMesh_readOFF(argv[1]);
  bool ok = mesh->nv == 4;
  if (std::strcmp(argv[2], "molecular") == 0) {
    ok = matches_molecular_fixture(mesh, argv[1]);
  } else if (std::strcmp(argv[2], "pair") == 0) {
    ok = has_pair_boundary(mesh);
  } else if (std::strcmp(argv[2], "tet") == 0) {
    ok = ok && mesh->nf == 4;
  } else {
    ok = ok && mesh->nf == 2 && mesh->face[1].c == 3;
    if (std::strcmp(argv[2], "color") == 0)
      ok = ok && mesh->face_markers && mesh->face_markers[0] == 1210 &&
           mesh->face_markers[1] == 110;
    else
      ok = ok && !mesh->face_markers;
  }
  SurfaceMesh_dtor(mesh);
  return ok ? 0 : 2;
}
