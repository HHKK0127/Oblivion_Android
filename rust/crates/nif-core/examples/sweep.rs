//! Parse one NIF and print a one-line summary (corpus sweep, read-only).
//!
//! Exit codes: 0 = parsed, 3 = parse error, 2 = unusable argument.
//! A panic exits 101 with the message on stderr.

use std::collections::BTreeMap;

fn main() {
    let path = match std::env::args().nth(1) {
        Some(p) => p,
        None => std::process::exit(2),
    };
    let data = match std::fs::read(&path) {
        Ok(d) => d,
        Err(_) => {
            println!("ERR Io");
            std::process::exit(3);
        }
    };
    let mut parser = nif_core::NifParser::new();
    match parser.parse_from_data(&data) {
        Ok(()) => {
            let mut types: BTreeMap<String, u32> = BTreeMap::new();
            for index in 0..parser.block_count() {
                *types.entry(parser.block_type_name(index)).or_insert(0) += 1;
            }
            let joined = types
                .iter()
                .map(|(name, count)| format!("{name}:{count}"))
                .collect::<Vec<_>>()
                .join(",");
            println!(
                "OK blocks={} version=0x{:08X} types={}",
                parser.block_count(),
                parser.header().version,
                joined
            );
        }
        Err(error) => {
            println!("ERR {:?}", error);
            std::process::exit(3);
        }
    }
}
