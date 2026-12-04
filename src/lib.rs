mod boilerplate;
pub use boilerplate::*;

pub mod counter {
    use std::cmp::Reverse;
    use std::collections::{BinaryHeap, HashMap, hash_map};
    use std::hash::Hash;
    use std::ops::{Deref, DerefMut};
    pub struct Counter<T: Eq + Hash>(HashMap<T, usize>);

    impl<T: Eq + Hash> Counter<T> {
        pub fn new() -> Self {
            Counter(HashMap::new())
        }

        // Returns 0 instead of None if the item isn't present
        pub fn count(&self, item: &T) -> usize {
            *self.0.get(item).unwrap_or(&0)
        }

        // Increments an item's count by 1
        pub fn add(&mut self, item: T) {
            *self.0.entry(item).or_insert(0) += 1;
        }

        // Returns items sorted from highest count to lowest
        pub fn sort_most_common(&self) -> Vec<(&T, usize)> {
            let mut items: Vec<(&T, usize)> = self.0.iter().map(|(k, &v)| (k, v)).collect();
            items.sort_by_key(|a| std::cmp::Reverse(a.1));
            items
        }
    }

    impl<T: Eq + Hash + Ord> Counter<T> {
        pub fn most_common_n(&self, n: usize) -> Vec<(&T, usize)> {
            self.iter()
                .fold(BinaryHeap::with_capacity(n + 1), |mut heap, entry| {
                    heap.push(Reverse((entry.1, entry.0)));

                    if heap.len() > n {
                        heap.pop();
                    }
                    heap
                })
                .into_iter()
                .map(|item| {
                    let Reverse((cnt, it)) = item;
                    (it, *cnt)
                })
                .collect()
        }
    }

    impl<T: Eq + Hash> Default for Counter<T> {
        fn default() -> Self {
            Self::new()
        }
    }

    impl<T: Eq + Hash> FromIterator<T> for Counter<T> {
        fn from_iter<I: IntoIterator<Item = T>>(iter: I) -> Self {
            Counter(iter.into_iter().fold(HashMap::new(), |mut acc, elem| {
                *acc.entry(elem).or_insert(0) += 1;
                acc
            }))
        }
    }

    impl<T: Eq + Hash> DerefMut for Counter<T> {
        fn deref_mut(&mut self) -> &mut Self::Target {
            &mut self.0
        }
    }

    impl<T: Eq + Hash> Deref for Counter<T> {
        type Target = HashMap<T, usize>;

        fn deref(&self) -> &Self::Target {
            &self.0
        }
    }

    // 1. Owned iteration: `for (item, count) in counter`
    impl<T: Eq + Hash> IntoIterator for Counter<T> {
        type Item = (T, usize);
        type IntoIter = hash_map::IntoIter<T, usize>;

        fn into_iter(self) -> Self::IntoIter {
            self.0.into_iter()
        }
    }

    // 2. Shared reference iteration: `for (item, count) in &counter`
    impl<'a, T> IntoIterator for &'a Counter<T>
    where
        T: Eq + Hash,
    {
        type Item = (&'a T, &'a usize);
        type IntoIter = hash_map::Iter<'a, T, usize>;

        fn into_iter(self) -> Self::IntoIter {
            self.0.iter()
        }
    }

    // 3. Mutable reference iteration: `for (item, count) in &mut counter`
    impl<'a, T> IntoIterator for &'a mut Counter<T>
    where
        T: Eq + Hash,
    {
        type Item = (&'a T, &'a mut usize);
        type IntoIter = hash_map::IterMut<'a, T, usize>;

        fn into_iter(self) -> Self::IntoIter {
            self.0.iter_mut()
        }
    }
}

pub mod grid {
    use crate::vector::Vec2;
    use std::ops::{Index, IndexMut};

    pub struct Grid {
        cells: Vec<u8>,
        width: usize,
        height: usize,
    }

    impl Grid {
        pub fn parse(input: &str) -> Self {
            let width = input.lines().next().map_or(0, str::len);
            let height = input.lines().count();
            let cells: Vec<u8> = input.lines().flat_map(str::bytes).collect();
            assert_eq!(cells.len(), width * height, "ragged grid");
            Self {
                cells,
                width,
                height,
            }
        }

        pub fn try_get(&self, pos: Vec2<isize>) -> Option<u8> {
            let Vec2(row, col) = pos;
            let (nr, nc) = self.dims_signed();
            (0 <= row && row < nr && 0 <= col && col < nc)
                .then(|| self.cells[(row * nc + col) as usize])
        }

        /// returns grid[row % height, col % width]
        pub fn wrapping_get(&self, pos: Vec2<isize>) -> u8 {
            let Vec2(row, col) = pos;
            let row = row.rem_euclid(self.height as isize) as usize;
            let col = col.rem_euclid(self.width as isize) as usize;
            self.cells[row * self.width + col]
        }

        /// Iterates in row-major order
        pub fn positions(&self) -> impl Iterator<Item = Vec2<isize>> + '_ {
            (0..self.height)
                .flat_map(move |r| (0..self.width).map(move |c| Vec2(r as isize, c as isize)))
        }

        pub fn width(&self) -> usize {
            self.width
        }

        pub fn height(&self) -> usize {
            self.height
        }

        pub fn dims(&self) -> (usize, usize) {
            (self.height, self.width)
        }

        pub fn dims_signed(&self) -> (isize, isize) {
            (self.height as isize, self.width as isize)
        }
    }

    impl Index<(usize, usize)> for Grid {
        type Output = u8;

        fn index(&self, (row, col): (usize, usize)) -> &u8 {
            assert!(row < self.height && col < self.width, "out of bounds");
            &self.cells[row * self.width + col]
        }
    }

    impl IndexMut<(usize, usize)> for Grid {
        fn index_mut(&mut self, (row, col): (usize, usize)) -> &mut u8 {
            assert!(row < self.height && col < self.width, "out of bounds");
            &mut self.cells[row * self.width + col]
        }
    }
}

pub mod vector {
    use derive_more::{Add, AddAssign, From, Into, Mul, Neg, Sub, SubAssign};
    #[derive(
        Clone,
        Copy,
        Debug,
        Default,
        PartialEq,
        Eq,
        Hash,
        Add,
        Sub,
        Neg,
        AddAssign,
        SubAssign,
        Mul,
        Into,
        From,
    )]
    pub struct Vec2<T>(pub T, pub T);

    impl<T> Vec2<T> {
        pub const fn new(x: T, y: T) -> Self {
            Self(x, y)
        }

        pub fn try_cast<U>(value: Vec2<U>) -> Result<Self, T::Error>
        where
            T: TryFrom<U>,
        {
            let Vec2(a, b) = value;
            Ok(Vec2(a.try_into()?, b.try_into()?))
        }
    }

    impl<T: Copy> Vec2<T> {
        pub fn tuple(self) -> (T, T) {
            (self.0, self.1)
        }
    }

    pub mod directions {
        use super::Vec2;
        type Pos = Vec2<isize>;
        pub const UP: Pos = Vec2::new(-1, 0);
        pub const DOWN: Pos = Vec2::new(1, 0);
        pub const LEFT: Pos = Vec2::new(0, -1);
        pub const RIGHT: Pos = Vec2::new(0, 1);

        pub const NORTH: Pos = UP;
        pub const SOUTH: Pos = DOWN;
        pub const EAST: Pos = RIGHT;
        pub const WEST: Pos = LEFT;

        /// Cardinal directions clockwise starting at UP
        pub const CARDINALS_CW: [Pos; 4] = [UP, RIGHT, DOWN, LEFT];
    }
}
