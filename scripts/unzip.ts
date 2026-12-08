/* Copyright (C) Noise Engineering
 * SPDX-License-Identifier: MIT
 */

import { closeSync, fstatSync, mkdirSync, openSync, readSync, writeFileSync } from "node:fs";
import { dirname, resolve, sep } from "node:path";
import { crc32, inflateRawSync } from "node:zlib";

const EOCD_SIG = 0x06054b50;
const EOCD_SIZE = 22;
const MAX_COMMENT = 0xffff;
const CENTRAL_SIG = 0x02014b50;
const CENTRAL_SIZE = 46;
const LOCAL_SIZE = 30;
const ZIP64_COUNT = 0xffff;
const ZIP64_OFFSET = 0xffffffff;
const STORED = 0;
const DEFLATED = 8;

function readAt(fd: number, offset: number, length: number): Buffer {
  const buf = Buffer.alloc(length);
  let done = 0;
  while (done < length) {
    const n = readSync(fd, buf, done, length - done, offset + done);
    if (n === 0) throw new Error(`truncated at ${offset + done}`);
    done += n;
  }
  return buf;
}

function extractEntries(fd: number, dir: string): void {
  const size = fstatSync(fd).size;
  const tailSize = Math.min(size, EOCD_SIZE + MAX_COMMENT);
  const tail = readAt(fd, size - tailSize, tailSize);
  let end = tailSize - EOCD_SIZE;
  while (end >= 0 && tail.readUInt32LE(end) !== EOCD_SIG) end--;
  if (end < 0) throw new Error("no end of central directory");
  const count = tail.readUInt16LE(end + 10);
  const centralOffset = tail.readUInt32LE(end + 16);
  if (count === ZIP64_COUNT || centralOffset === ZIP64_OFFSET) throw new Error("zip64 is not supported");
  const central = readAt(fd, centralOffset, tail.readUInt32LE(end + 12));
  const root = resolve(dir);
  let off = 0;
  for (let i = 0; i < count; i++) {
    if (central.readUInt32LE(off) !== CENTRAL_SIG) throw new Error(`bad central directory entry ${i}`);
    const method = central.readUInt16LE(off + 10);
    const crc = central.readUInt32LE(off + 16);
    const packedSize = central.readUInt32LE(off + 20);
    const nameLength = central.readUInt16LE(off + 28);
    const local = central.readUInt32LE(off + 42);
    const name = central.toString("utf8", off + CENTRAL_SIZE, off + CENTRAL_SIZE + nameLength);
    off += CENTRAL_SIZE + nameLength + central.readUInt16LE(off + 30) + central.readUInt16LE(off + 32);
    const path = resolve(root, name);
    if (path !== root && !path.startsWith(root + sep)) throw new Error(`${name} is outside the archive`);
    if (name.endsWith("/")) {
      mkdirSync(path, { recursive: true });
      continue;
    }
    if (method !== STORED && method !== DEFLATED) throw new Error(`${name} uses compression method ${method}`);
    const header = readAt(fd, local, LOCAL_SIZE);
    const start = local + LOCAL_SIZE + header.readUInt16LE(26) + header.readUInt16LE(28);
    const packed = readAt(fd, start, packedSize);
    const data = method === DEFLATED ? inflateRawSync(packed) : packed;
    if (crc32(data) !== crc) throw new Error(`${name} has the wrong checksum`);
    mkdirSync(dirname(path), { recursive: true });
    writeFileSync(path, data);
  }
}

export function unzip(archive: string, dir: string): void {
  const fd = openSync(archive, "r");
  try {
    extractEntries(fd, dir);
  } catch (e) {
    throw new Error(`unzip ${archive} to ${dir} failed: ${(e as Error).message} (cwd ${process.cwd()})`);
  } finally {
    closeSync(fd);
  }
}
