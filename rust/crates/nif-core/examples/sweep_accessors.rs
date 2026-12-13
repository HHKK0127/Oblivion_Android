//! Parse one NIF and then run every accessor the engine can call (corpus sweep).
//!
//! Prints `PARSE_OK ...` as soon as the block walk succeeds, then `OK ...` after
//! all accessors return without panicking. Exit 0 = all good, 3 = parse error,
//! 2 = argument error. A panic exits 101; a `PARSE_OK` on stdout means the
//! failure happened in an accessor, not in the walk.

use std::hint::black_box;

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
    if let Err(error) = parser.parse_from_data(&data) {
        println!("ERR {:?}", error);
        std::process::exit(3);
    }
    let blocks = parser.block_count();
    println!("PARSE_OK blocks={blocks}");

    let mut touched = 0u64;
    for index in 0..blocks {
        touched ^= black_box(parser.parse_tri_strips_data(index)).is_some() as u64;
        touched ^= black_box(parser.parse_string_palette(index)).is_some() as u64;
    }
    touched ^= black_box(parser.parse_skin_instance()).is_some() as u64;
    touched ^= black_box(parser.parse_skin_data()).is_some() as u64;
    touched ^= black_box(parser.parse_skin_partition()).is_some() as u64;
    touched ^= black_box(parser.parse_collision_object()).is_some() as u64;
    touched ^= black_box(parser.parse_rigid_body()).is_some() as u64;
    touched ^= black_box(parser.parse_shape()).is_some() as u64;
    touched ^= black_box(parser.parse_controller_manager()).is_some() as u64;
    touched ^= black_box(parser.parse_controller_sequence()).is_some() as u64;
    touched ^= black_box(parser.parse_keyframe_data()).is_some() as u64;
    touched ^= black_box(parser.parse_float_data()).is_some() as u64;
    touched ^= black_box(parser.parse_pos_data()).is_some() as u64;
    // Geometry decode (NiTriShape / NiTriStrips + payload) is the public
    // "parse_geometry" entry: Decoder::run over every shape block.
    let meshes = black_box(parser.extract_all_geometry()).len() as u64;
    touched ^= meshes;
    println!("OK blocks={blocks} meshes={meshes} touched={touched}");
}
