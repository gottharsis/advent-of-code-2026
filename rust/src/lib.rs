mod boilerplate;
pub use boilerplate::*;
pub mod shared_tests;

pub mod counter {
    use std::collections::HashMap;
    use std::hash::Hash;

    /// Lookup helper for `HashMap`s built by `Itertools::counts`.
    pub trait CountExt<T> {
        fn count(&self, item: &T) -> usize;
    }

    impl<T: Eq + Hash> CountExt<T> for HashMap<T, usize> {
        fn count(&self, item: &T) -> usize {
            self.get(item).copied().unwrap_or(0)
        }
    }
}

pub mod grid {
    use crate::vector::Vec2;
    use std::ops::{Index, IndexMut};

    pub struct Grid {
        cells: Vec<u8>,
        pub width: usize,
        pub height: usize,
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
            let (row, col) = (usize::try_from(row).ok()?, usize::try_from(col).ok()?);
            (row < self.height && col < self.width).then(|| self[(row, col)])
        }

        /// Iterates in row-major order
        pub fn positions(&self) -> impl Iterator<Item = Vec2<isize>> + '_ {
            (0..self.height)
                .flat_map(move |r| (0..self.width).map(move |c| Vec2(r as isize, c as isize)))
        }

        pub fn dims(&self) -> (usize, usize) {
            (self.height, self.width)
        }
    }

    impl Index<(usize, usize)> for Grid {
        type Output = u8;

        fn index(&self, (row, col): (usize, usize)) -> &u8 {
            debug_assert!(row < self.height && col < self.width, "out of bounds");
            &self.cells[row * self.width + col]
        }
    }

    impl IndexMut<(usize, usize)> for Grid {
        fn index_mut(&mut self, (row, col): (usize, usize)) -> &mut u8 {
            debug_assert!(row < self.height && col < self.width, "out of bounds");
            &mut self.cells[row * self.width + col]
        }
    }
}

pub mod vector {
    use derive_more::{Add, AddAssign, From, Mul, Neg, Sub, SubAssign};

    #[rustfmt::skip]
    #[derive(Clone, Copy, Debug, Default, PartialEq, Eq, Hash, Add, Sub, Neg, AddAssign, SubAssign, Mul, From)]
    pub struct Vec2<T>(pub T, pub T);

    impl<T> Vec2<T> {
        pub const fn new(x: T, y: T) -> Self {
            Self(x, y)
        }
    }

    pub mod directions {
        use super::Vec2;
        type Pos = Vec2<isize>;
        pub const UP: Pos = Vec2::new(-1, 0);
        pub const DOWN: Pos = Vec2::new(1, 0);
        pub const LEFT: Pos = Vec2::new(0, -1);
        pub const RIGHT: Pos = Vec2::new(0, 1);
    }
}
