advent_of_code_2026::aoc_main!();
use advent_of_code_2026::{grid::Grid, vector::Vec2};
use itertools::iproduct;

const CORNER: u8 = b'#';

fn part1(input: &str) -> usize {
    let grid = Grid::parse(input);
    let (h, w) = grid.dims();

    let max_size = usize::min(h - 1, w - 1);
    let is_corner = |i, j| grid[(i, j)] == CORNER;

    (1..=max_size)
        .flat_map(|size| {
            iproduct!(0..(h - size), 0..(w - size)).filter(move |&(top, left)| {
                iproduct!([top, top + size], [left, left + size]).all(|(i, j)| is_corner(i, j))
            })
        })
        .count()
}

fn part2(input: &str) -> usize {
    // Strategy: look at corner 1, and corner 2 which is the "top" edge of the square.
    // Then, with delta_r and delta_c, corner 3 = corner 2 + (-delta_c, delta_r)
    // and corner 4 is corner 1 + (-delta_c, delta_r)
    //
    // the "top" edge will always be in q3 (delta_r >= 0, delta_c > 0)

    let grid = Grid::parse(input);
    let (h, w) = grid.dims();

    // helpers
    let flip = |Vec2(a, b): Vec2<isize>| Vec2::new(b, -a);
    let is_corner = |pos: Vec2<isize>| grid.try_get(pos) == Some(CORNER);

    let mut squares = 0;
    for topleft in grid.positions().filter(|p| is_corner(*p)) {
        for topright in iproduct!((topleft.0)..(h as isize), (topleft.1 + 1)..(w as isize))
            .map(Vec2::from)
            .filter(|p| is_corner(*p))
        {
            let right_delta = topright - topleft;
            let down_delta = flip(right_delta);

            let bottomright = topright + down_delta;
            let bottomleft = topleft + down_delta;

            let is_square = is_corner(bottomleft) && is_corner(bottomright);

            if is_square {
                squares += 1;
            }
        }
    }

    squares
}

#[cfg(test)]
mod tests {
    use advent_of_code_2026::test_cases;

    use super::*;
    test_cases!(
        test_part1,
        part1,
        [
            (
                indoc::indoc!(
                    "
                    #...#
                    .....
                    .....
                    .....
                    #...#
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    .....
                    .....
                    .##..
                    .##..
                    .....
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    .#..#
                    .....
                    .....
                    .#..#
                    .....
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    #.###
                    .##.#
                    ##.##
                    .#.#.
                    .##.#
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    #..#
                    .##.
                    .##.
                    #..#
                    "
                ),
                2
            ),
            (
                indoc::indoc!(
                    "
                    #...#
                    .....
                    ..#.#
                    .....
                    #.#.#
                    "
                ),
                2
            ),
            (
                indoc::indoc!(
                    "
                    #...#..
                    .......
                    ..#...#
                    .......
                    #...#..
                    .......
                    ..#...#
                    "
                ),
                2
            ),
            (
                indoc::indoc!(
                    "
                    .##..
                    .##.#
                    .....
                    #.##.
                    ..##.
                    "
                ),
                2
            ),
        ]
    );

    test_cases!(
        test_part2,
        part2,
        [
            (
                indoc::indoc!(
                    "
                    #...#
                    .....
                    .....
                    .....
                    #...#
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    .#...
                    ....#
                    .....
                    #....
                    ...#.
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    ..#..
                    .....
                    #...#
                    .....
                    ..#..
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    ....#..
                    .......
                    #......
                    .......
                    ......#
                    .......
                    ..#....
                    "
                ),
                1
            ),
            (
                indoc::indoc!(
                    "
                    #..#..#
                    .......
                    .......
                    #..#..#
                    .......
                    .......
                    #..#..#
                    "
                ),
                6
            ),
            (
                indoc::indoc!(
                    "
                    ..#....
                    ....#..
                    .#....#
                    ...#...
                    #....#.
                    ..#....
                    ....#..
                    "
                ),
                6
            ),
            (
                indoc::indoc!(
                    "
                    #.###
                    .##.#
                    ##.##
                    .#.#.
                    .##.#
                    "
                ),
                5
            ),
            (
                indoc::indoc!(
                    "
                    #######
                    #######
                    #######
                    #######
                    #######
                    #######
                    #######
                    "
                ),
                196
            )
        ]
    );
}
