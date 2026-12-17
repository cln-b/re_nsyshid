import { readdirSync, readFileSync, writeFileSync, mkdirSync, rmSync, statSync } from "node:fs";
import { dirname } from "node:path";
import { gzipSync } from "node:zlib";

const out = "sd/wiiu/re_nsyshid/web";
rmSync("sd", { recursive: true, force: true });

for (const file of readdirSync("dist", { recursive: true })) {
  if (statSync(`dist/${file}`).isDirectory()) continue;
  const data = gzipSync(readFileSync(`dist/${file}`));
  if (data.length >= 1024 * 1024) throw new Error(`${file} is too big`);
  mkdirSync(dirname(`${out}/${file}`), { recursive: true });
  writeFileSync(`${out}/${file}.gz`, data);
}
