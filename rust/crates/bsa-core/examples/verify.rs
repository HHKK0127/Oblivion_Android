//! Read-only extraction check for an Oblivion BSA (#264).
//!
//! Verifies that the record size (with the compression toggle bits masked) is
//! the stored byte count, that decompression works, and that the first bytes
//! match the file type. Writes nothing.
//!
//! Usage: cargo run -q -p bsa-core --example verify -- <archive.bsa>

use bsa_core::{Archive, Entry};

fn magic_ok(entry: &Entry, data: &[u8]) -> Option<bool> {
    match entry.extension.as_slice() {
        b"dds" => Some(data.starts_with(b"DDS ")),
        b"nif" => Some(
            data.starts_with(b"NetImmerse File Format")
                || data.starts_with(b"Gamebryo File Format")
                || data.starts_with(b"NetImmerse"),
        ),
        b"xml" => {
            // Some shipped XML starts with CR/LF or a UTF-8 BOM.
            let mut rest = data;
            if rest.starts_with(&[0xEF, 0xBB, 0xBF]) {
                rest = &rest[3..];
            }
            let rest = rest
                .iter()
                .skip_while(|b| matches!(b, b'\t' | b'\n' | b'\r' | b' '))
                .copied()
                .collect::<Vec<u8>>();
            Some(rest.first().map_or(false, |b| *b == b'<'))
        }
        b"txt" => Some(true), // zero-byte text files exist (menu_labels.txt)
        _ => None,
    }
}

fn main() {
    let path = std::env::args().nth(1).expect("usage: verify <archive.bsa>");
    let mut archive = Archive::new();
    if let Err(error) = archive.open(&path) {
        eprintln!("open failed: {error}");
        std::process::exit(2);
    }
    println!("file={path}");

    let count = archive.entries().len();
    let mut size_bad = 0usize;
    let mut magic_checked = 0usize;
    let mut magic_bad = 0usize;
    let mut compressed_checked = 0usize;

    for index in 0..count {
        let entry = archive.entries()[index].clone();
        let raw = match archive.extract_raw(index) {
            Ok(bytes) => bytes.to_vec(),
            Err(error) => {
                println!(
                    "  EXTRACT FAILED {}: {error}",
                    String::from_utf8_lossy(&entry.full_path)
                );
                size_bad += 1;
                continue;
            }
        };
        if raw.len() as u32 != entry.size {
            size_bad += 1;
            if size_bad <= 5 {
                println!(
                    "  SIZE MISMATCH {} record={} bytes={}",
                    String::from_utf8_lossy(&entry.full_path),
                    entry.size,
                    raw.len()
                );
            }
        }
        let data = if entry.compressed {
            match archive.extract_decompressed(index) {
                Ok(bytes) => {
                    compressed_checked += 1;
                    bytes.to_vec()
                }
                Err(error) => {
                    println!(
                        "  DECOMPRESS FAILED {}: {error}",
                        String::from_utf8_lossy(&entry.full_path)
                    );
                    size_bad += 1;
                    continue;
                }
            }
        } else {
            raw.clone()
        };
        if let Some(ok) = magic_ok(&entry, &data) {
            magic_checked += 1;
            if !ok {
                magic_bad += 1;
                if magic_bad <= 5 {
                    println!(
                        "  MAGIC MISMATCH {} head={:?}",
                        String::from_utf8_lossy(&entry.full_path),
                        &data[..data.len().min(12)]
                    );
                }
            }
        }
    }

    println!(
        "entries={count} size_ok={} size_bad={size_bad} magic_checked={magic_checked} magic_bad={magic_bad} decompressed={compressed_checked}",
        count - size_bad
    );
    if size_bad != 0 || magic_bad != 0 {
        std::process::exit(1);
    }
}
