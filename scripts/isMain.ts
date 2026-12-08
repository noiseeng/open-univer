/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

import { realpathSync } from "node:fs";
import { pathToFileURL } from "node:url";

export function isMain(moduleUrl: string): boolean {
  const entry = process.argv[1];
  if (entry === undefined || entry === "") return false;
  try {
    return pathToFileURL(realpathSync(entry)).href === moduleUrl;
  } catch {
    return false;
  }
}
