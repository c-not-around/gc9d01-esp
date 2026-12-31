import copy
import json
import os
import sys


def main():
    if len(sys.argv) < 4:
        print("Usage: compile_commands_builder.py <build_dir> <source_dir> <out_dir>")
        sys.exit(1)
    build_dir  = os.path.abspath(sys.argv[1])
    source_dir = os.path.abspath(sys.argv[2])
    out_dir    = os.path.abspath(sys.argv[3])
    src_json   = os.path.join(build_dir, "compile_commands.json")
    dst_json   = os.path.join(out_dir, "compile_commands.json")
    if not os.path.exists(src_json):
        print(f"Error: {src_json} not found")
        sys.exit(1)
    with open(src_json, "r", encoding="utf-8") as f:
        db = json.load(f)
    extra_entries = []
    for entry in db:
        file_path = entry.get("file", "")
        if file_path.endswith(".ino.cpp"):
            ino_name          = os.path.basename(file_path)[:-4]
            real_ino_path     = os.path.join(source_dir, ino_name)
            new_entry         = copy.deepcopy(entry)
            new_entry["file"] = real_ino_path
            if "arguments" in new_entry and "-xc++" not in new_entry["arguments"]:
                args = new_entry["arguments"]
                if "-c" in args:
                    index = args.index("-c")
                    args.insert(index, "-xc++")
            extra_entries.append(new_entry)
    db.extend(extra_entries)
    with open(dst_json, "w", encoding="utf-8") as f:
        json.dump(db, f, indent=2)
    print(f"Updated compile_commands.json (+{len(extra_entries)} .ino entries)")


if __name__ == "__main__":
    main()