#pragma once


// Whether the cell v can leave or join a set of cells, from the 8 cells around it, so that a
// pattern stays, which must hold before. CellsAround(in) reads them: in(y, x) tells if the cell y
// rows down and x columns right of v is in the set, for y and x in -1, 0, 1, and must be false off
// the grid. CellsAround(r, ur, u, ul, l, dl, d, dr) takes them as they are, from the right one
// counterclockwise. The rest is the cells out of the set and off the grid:
// - CanFlip48: the set in one piece by 4 directions, and the rest by 8: no holes;
// - CanFlip44: the set and the rest each in one piece by 4 directions: no holes, and no cells out
//   of the set that meet the others only at a corner;
// - CanFlip84: the set in one piece by 8 directions, and the rest by 4: no holes, even of those
//   closed only at corners;
// - CanFlip88: the set and the rest each in one piece by 8 directions;
// - CanFlip4, CanFlip8: the set in one piece by 4 or 8 directions, with holes or not.
// None of them looks at v itself: true lets v both leave and join, so that a flip can always be
// undone. The first three are exact. With the others, false may also be for a flip that keeps the
// pattern only one way, or by parts around v that are joined elsewhere, round a hole or across a
// corner, which only a search of the grid can tell.
//
// Example: move v from region a to region b, each in one piece by 4 directions and without holes.
//
//   Grid<int, SIZE> region;  // of grid.h, with the margin -1
//   auto around = [&](int v, int r) {
//     return CellsAround([&](int y, int x) { return region[v + y * region.Stride() + x] == r; });
//   };
//   if (CanFlip48(around(v, a)) && CanFlip48(around(v, b))) region[v] = b;

// The 8 cells around v, from the right one counterclockwise, in the set or not.
struct CellsAround {
  bool r, ur, u, ul, l, dl, d, dr;

  CellsAround(bool r, bool ur, bool u, bool ul, bool l, bool dl, bool d, bool dr)
      : r(r), ur(ur), u(u), ul(ul), l(l), dl(dl), d(d), dr(dr) {}
  template <typename F>
  CellsAround(F in)
      : r(in(0, 1)), ur(in(-1, 1)), u(in(-1, 0)), ul(in(-1, -1)),
        l(in(0, -1)), dl(in(1, -1)), d(in(1, 0)), dr(in(1, 1)) {}

  // The connectivity numbers of Yokoi: the sides of v in the set, less the pairs of them next to
  // each other and joined through the corner between them. This is the number of the parts of the
  // set that touch v by 4 directions, but 0 if all 8 cells are in the set.
  int N4() const {
    return r + u + l + d - (r & u & ur) - (u & l & ul) - (l & d & dl) - (d & r & dr);
  }
  // The same for the sides out of the set. This is the number of the parts of the set around v by
  // 8 directions, but 0 if all 4 sides are in the set.
  int N8() const {
    return !r + !u + !l + !d - (!r & !u & !ur) - (!u & !l & !ul) - (!l & !d & !dl) -
           (!d & !r & !dr);
  }
  // Whether the cells of the set that touch v by 4 directions are in one part by 4 directions.
  bool Set4() const { return (N4() == 1) | (r & u & l & d & ur & ul & dl & dr); }
  // Whether the cells of the set around v are in one part by 8 directions.
  bool Set8() const { return (N8() == 1) | (r & u & l & d); }
  // The same for the cells out of the set.
  bool Rest4() const { return (N8() == 1) | !(r | u | l | d | ur | ul | dl | dr); }
  bool Rest8() const { return (N4() == 1) | !(r | u | l | d); }
};

inline bool CanFlip48(const CellsAround& c) { return c.N4() == 1; }  // Set4() & Rest8()

inline bool CanFlip44(const CellsAround& c) {  // Set4() & Rest4()
  return (c.N4() == 1) & (c.N8() == 1);
}

inline bool CanFlip84(const CellsAround& c) { return c.N8() == 1; }  // Set8() & Rest4()

inline bool CanFlip88(const CellsAround& c) { return c.Set8() & c.Rest8(); }

inline bool CanFlip4(const CellsAround& c) { return c.Set4(); }

inline bool CanFlip8(const CellsAround& c) { return c.Set8(); }
