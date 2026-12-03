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
