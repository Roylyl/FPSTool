import { cp, mkdir } from "node:fs/promises";
import { join } from "node:path";

export async function generateConfigPresets(projectRoot, destination) {
  await mkdir(destination, { recursive: true });
  for (const name of ["full-legit.cfg", "legit.cfg", "semi-rage.cfg"]) {
    await cp(join(projectRoot, "configs", name), join(destination, name));
  }
}
