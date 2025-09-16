import os
import hashlib
import csv
import random
import string
from pathlib import Path

try:
    script_dir = Path(__file__).resolve().parent
except NameError:
    script_dir = Path.cwd()

output_dir = script_dir / "test_files"
output_dir.mkdir(parents=True, exist_ok=True)

def random_content(size=128):
    return ''.join(random.choices(string.ascii_letters + string.digits, k=size)).encode('utf-8')

all_files = []

for i in range(100):
    filename = output_dir / f"normal_{i}.bin"
    if not filename.exists():
        data = random_content(128)
        filename.write_bytes(data)
        print(f"File '{filename}' created.")
    else:
        print(f"File '{filename}' already exists.")

for i in range(100):
    filename = output_dir / f"virus_{i}.bin"
    if not filename.exists():
        data = random_content(128)
        filename.write_bytes(data)
        print(f"File '{filename}' created.")
    else:
        data = filename.read_bytes()
        print(f"File '{filename}' already exists, hash recalculated.")

    md5_hash = hashlib.md5(data).hexdigest()
    all_files.append((md5_hash, "Malicious"))

csv_path = script_dir / "hashes.csv"

with csv_path.open("w", newline='') as csvfile:
    writer = csv.writer(csvfile, delimiter=';')
    for md5_hash, verdict in all_files:
        writer.writerow([md5_hash, verdict])

print(f"CSV file created/updated successfully: {csv_path}")
print(f"Total malicious files hashed: {len(all_files)}")
print(f"All files are located in: {output_dir}")
