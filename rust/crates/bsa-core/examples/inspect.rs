//! Read-only inspection of an Oblivion BSA archive.
//!
//! Prints the header, then checks every file record's stored hash against
//! `hash::compute_file_hash(full_path)` and counts the folder names. Used to
//! validate the parser against shipped archives (#264); writes nothing.
//!
//! Usage: cargo run -q -p bsa-core --example inspect -- <archive.bsa>

use bsa_core::{hash, Archive};
use std::collections::BTreeSet;

fn main() {
    let path = std::env::args()
        .nth(1)
        .expect("usage: inspect <archive.bsa>");
    let mut archive = Archive::new();
    if let Err(error) = archive.open(&path) {
        eprintln!("open failed: {error}");
        std::process::exit(2);
    }
    let header = archive.header();
    println!("file={path}");
    println!(
        "magic=0x{:08X} version=0x{:X} flags=0x{:X} folders={} files={}",
        header.magic,
        header.version,
        header.archive_flags,
        header.folder_count,
        header.file_count
    );

    let mut folders = BTreeSet::new();
    let mut ok = 0usize;
    let mut bad = 0usize;
    let mut compressed = 0usize;
    let mut samples = 0usize;
    for entry in archive.entries() {
        folders.insert(entry.folder_path.clone());
        let calculated = hash::compute_file_hash(&entry.full_path);
        if calculated == entry.hash {
            ok += 1;
        } else {
            bad += 1;
            if bad <= 5 {
                println!(
                    "  HASH MISMATCH {} stored=0x{:016X} calc=0x{:016X}",
                    String::from_utf8_lossy(&entry.full_path),
                    entry.hash,
                    calculated
                );
            }
        }
        if entry.compressed {
            compressed += 1;
        }
        if samples < 5 {
            println!(
                "  {} size={} offset=0x{:X} compressed={}",
                String::from_utf8_lossy(&entry.full_path),
                entry.size,
                entry.offset,
                entry.compressed
            );
            samples += 1;
        }
    }

    println!(
        "folder names distinct={} (header {}); file hashes ok={} bad={}; compressed entries={}",
        folders.len(),
        header.folder_count,
        ok,
        bad,
        compressed
    );
    if bad != 0 || folders.len() as u32 != header.folder_count {
        std::process::exit(1);
    }
}
