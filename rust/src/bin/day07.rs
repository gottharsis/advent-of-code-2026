advent_of_code_2026::aoc_main!();
use z3::{SatResult, ast::Real};
fn parse_coords(coords: &str) -> (Real, Real) {
    let mut it = coords
        .split(',')
        .map(|s| Real::from_rational(s.parse::<i64>().unwrap(), 1));
    (it.next().unwrap(), it.next().unwrap())
}

fn literals(name: &str) -> (Real, Real) {
    (
        Real::new_const(format!("{name}_x")),
        Real::new_const(format!("{name}_y")),
    )
}
fn handle_line(s: &mut z3::Solver, line: &str) {
    let parts = line.split(' ').collect::<Vec<&str>>();
    match parts.as_slice() {
        [a, "is", "at", a_coords] => {
            let (ax, ay) = literals(a);
            let (px, py) = parse_coords(a_coords);

            s.assert(ax.eq(px));
            s.assert(ay.eq(py));
        }

        [a, "is", delta, "from", b] => {
            let (ax, ay) = literals(a);
            let (bx, by) = literals(b);
            let (dx, dy) = parse_coords(delta);

            s.assert(ax.eq(bx + dx));
            s.assert(ay.eq(by + dy));
        }
        [a, "is", "between", b, "and", c] => {
            let (ax, ay) = literals(a);
            let (bx, by) = literals(b);
            let (cx, cy) = literals(c);

            s.assert((&ax * Real::from_rational(2, 1)).eq(&bx + &cx));
            s.assert((&ay * Real::from_rational(2, 1)).eq(&by + &cy));
        }
        _ => {}
    }
}

fn find_coords(input: &str, target: &str) -> String {
    let mut s = z3::Solver::new();
    input
        .trim()
        .lines()
        .for_each(|line| handle_line(&mut s, line));
    if s.check() == SatResult::Sat {
        let m = s.get_model().unwrap();
        let (tx, ty) = literals(target);
        let tx = m.eval(&tx, true).unwrap();
        let ty = m.eval(&ty, true).unwrap();
        return format!("{tx},{ty}");
    }
    "NOT FOUND".to_string()
}

fn part1(_input: &str) -> String {
    find_coords(_input, "SHOVEL")
}

fn part2(_input: &str) -> String {
    find_coords(_input, "X")
}
