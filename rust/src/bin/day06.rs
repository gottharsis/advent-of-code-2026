use std::collections::HashMap;
use std::collections::HashSet;
use std::collections::VecDeque;

type AdjList<'a> = HashMap<&'a str, HashSet<&'a str>>;

advent_of_code_2026::aoc_main!();

fn build_graph(input: &str) -> AdjList<'_> {
    let mut adj = AdjList::new();
    for line in input.trim_end().lines() {
        let (u, vs) = line.split_once('-').unwrap();
        let vs = vs.split(',');

        for v in vs {
            adj.entry(u).or_default().insert(v);
            adj.entry(v).or_default().insert(u);
        }
    }
    adj
}

fn part1(_input: &str) -> String {
    let graph = build_graph(_input);

    let degree = graph.iter().map(|(a, b)| (a, b.len()));

    // initialize candidates to outer edge
    let mut candidates = degree
        .filter_map(|(u, deg)| (deg != 4).then_some(*u))
        .collect::<HashSet<&str>>();

    let mut seen = HashSet::new();
    while candidates.len() > 1 {
        let neighbors = candidates
            .iter()
            .flat_map(|u| graph.get(u).unwrap().iter().copied())
            .filter(|v| !seen.contains(*v))
            .collect::<HashSet<_>>();
        seen.extend(candidates);
        candidates = neighbors;
    }

    candidates.into_iter().next().unwrap().to_owned()
}

fn bfs<'a>(adj: &'a AdjList, start: &'a str) -> HashMap<&'a str, i64> {
    let mut dists = HashMap::new();
    dists.insert(start, 0);
    let mut queue = VecDeque::from([(start, 0)]);

    while let Some((u, du)) = queue.pop_front() {
        for v in adj.get(u).unwrap().iter() {
            if dists.contains_key(v) {
                continue;
            }
            dists.insert(v, du + 1);
            queue.push_back((v, du + 1));
        }
    }

    dists
}

const P: i128 = 4951;

fn assign_coords<'a>(graph: &'a AdjList) -> HashMap<&'a str, (i64, i64)> {
    let n = (graph.len() as i64).isqrt();
    let corners = graph
        .iter()
        .filter_map(|(k, v)| (v.len() == 2).then_some(*k))
        .take(2)
        .collect::<Vec<_>>();
    assert!(corners.len() == 2);
    let (c1, c2) = (corners[0], corners[1]);

    let d1 = bfs(graph, c1);
    let d2 = bfs(graph, c2);

    graph
        .keys()
        .copied()
        .map(|u| {
            let a = d1.get(u).unwrap();
            let b = d2.get(u).unwrap();
            let y = (a + b - n) / 2;
            let x = a - y;
            (u, (x, y))
        })
        .collect()
}

fn invert_33(m: [[f64; 3]; 3]) -> Option<[[f64; 3]; 3]> {
    // Cast entries to i128 to prevent overflow during cross-multiplication
    let [[a, b, c], [d, e, f], [g, h, i]] = m;

    // Compute the adjugate matrix (transposed cofactor matrix)
    let adj = [
        [(e * i - f * h), (c * h - b * i), (b * f - c * e)],
        [(f * g - d * i), (a * i - c * g), (c * d - a * f)],
        [(d * h - e * g), (b * g - a * h), (a * e - b * d)],
    ];

    // Determinant using the first row of M and first column of adjugate
    let det = a * adj[0][0] + b * adj[1][0] + c * adj[2][0];
    if det.abs() < 1e-9f64 {
        return None;
    }

    // Modular inverse of determinant via Fermat's Little Theorem: det^(p-2) mod p
    let inv_det = 1f64 / det;

    let inv = adj.map(|row| row.map(|val| val * inv_det));

    Some(inv)
}

fn matmul_33(m: [[f64; 3]; 3], n: [[f64; 3]; 3]) -> [[f64; 3]; 3] {
    let mut result = [[0f64; 3]; 3];
    for i in 0..3 {
        for j in 0..3 {
            for k in 0..3 {
                result[i][j] += m[i][k] * n[k][j];
            }
        }
    }
    result
}

fn matrix_vec(m: [[f64; 3]; 3], v: [f64; 3]) -> [f64; 3] {
    let mut result = [0f64; 3];
    for i in 0..3 {
        for j in 0..3 {
            result[i] += m[i][j] * v[j];
        }
    }
    result
}

fn part2(_input: &str) -> String {
    let graph = build_graph(_input);
    let coords = assign_coords(&graph);
    let a = coords.get("1").unwrap();
    let b = coords.get("2").unwrap();
    let c = coords.get("3").unwrap();

    let initial = [
        [a.0 as f64, b.0 as f64, c.0 as f64],
        [a.1 as f64, b.1 as f64, c.1 as f64],
        [1f64, 1f64, 1f64],
    ];
    let dest = [
        [47f64, 29f64, 56f64],
        [30f64, 59f64, 35f64],
        [1f64, 1f64, 1f64],
    ];

    let transform = matmul_33(dest, invert_33(initial).unwrap());
    let q = coords.get("2026").unwrap();

    let image = matrix_vec(transform, [q.0 as f64, q.1 as f64, 1f64]);
    format!("{},{}", image[0] as i32, image[1] as i32)
}
