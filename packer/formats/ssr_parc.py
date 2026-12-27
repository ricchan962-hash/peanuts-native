# A Ryu Ga Gotoku PARC archive (.par) with SLLZ v1 entries.
# A reader of shader_split.py: shader_readers.py has the contract.
import struct

MAGICS = ((0, b'PARC'),)
JOB = None
_EXTS = ('.fxo', '.pso', '.vso')
_GLSLC = b'\x91\x68\x86\x19'


def _unsllz_v1(buf):
    if len(buf) < 16 or buf[:4] != b'SLLZ' or buf[5] != 1:
        return None
    if buf[4] not in (0, 1):
        return None
    e = '<' if buf[4] == 0 else '>'
    hsz = struct.unpack_from(e + 'H', buf, 6)[0]
    dsz, csz = struct.unpack_from(e + 'II', buf, 8)
    end = min(len(buf), csz)
    pos, out = hsz, bytearray()
    if pos >= end:
        return None
    flg, bits = buf[pos], 8
    pos += 1
    while len(out) < dsz:
        m = bool(flg & 0x80)
        flg = (flg << 1) & 0xFF
        bits -= 1
        if bits == 0 and pos < end:
            flg, bits = buf[pos], 8
            pos += 1
        if m:
            if pos + 1 >= end:
                return None
            b0, b1 = buf[pos], buf[pos + 1]
            pos += 2
            ln = (b0 & 0xF) + 3
            off = ((b1 << 4) | (b0 >> 4)) + 1
            if off > len(out):
                return None
            for _ in range(ln):
                if len(out) >= dsz:
                    break
                out.append(out[-off])
        else:
            if pos >= end:
                return None
            out.append(buf[pos])
            pos += 1
    return bytes(out) if len(out) == dsz else None


def scan(ss, path, rel, head, args, found, trees):
    with ss.open(path, 'rb') as f:
        hdr = f.read(0x20)
        if len(hdr) < 0x20 or hdr[:4] != b'PARC' or hdr[5] != 1:
            return None
        nfc, fto, nfi, fito = struct.unpack_from('>4I', hdr, 0x10)
        f.seek(0, 2)
        fsz = f.tell()
        if fto > 0x10000000 or 0x20 + (nfc + nfi) * 0x40 > fto:
            return None
        if fito < fto or fito + nfi * 0x20 > fsz:
            return None
        f.seek(0x20 + nfc * 0x40)
        ns = f.read(nfi * 0x40)
        if len(ns) != nfi * 0x40:
            return None
        want = []
        for i in range(nfi):
            nm = ns[i * 64:(i + 1) * 64].split(b'\0', 1)[0].decode(
                'ascii', 'ignore')
            if nm.lower().endswith(_EXTS):
                want.append((i, nm))
        if not want:
            return rel, {}, set(), trees
        f.seek(fito)
        ftab = f.read(nfi * 0x20)
        for i, nm in want:
            flg, dsz, csz, off = struct.unpack_from('>4I', ftab, i * 32)
            comp = bool(flg & 0x80000000)
            need = csz if comp else dsz
            if need <= 0 or off + need > fsz:
                continue
            f.seek(off)
            raw = _unsllz_v1(f.read(need)) if comp else f.read(need)
            if raw and _GLSLC in raw:
                found += ss.glslc_shaders(raw, f'/{rel}#{nm}')
    return rel, ss.uniq_keys(found), ss.var_pairs(found), trees


def scan_main(ss, img, label):
    """Ryu Ga Gotoku SLLZ v1 shader blocks embedded in main."""
    out = []
    n = len(img)
    pos = img.find(b'SLLZ')
    while 0 <= pos <= n - 16:
        if img[pos + 4] in (0, 1) and img[pos + 5] == 1:
            e = '<' if img[pos + 4] == 0 else '>'
            hsz, dsz, csz = struct.unpack_from(
                e + 'HII', img, pos + 6
            )
            if (
                16 <= hsz < csz
                and 0 < dsz <= 16_000_000
                and pos + csz <= n
            ):
                raw = _unsllz_v1(bytes(img[pos:pos + csz]))
                if raw is not None:
                    if _GLSLC in raw:
                        out += (
                            ss.glslc_shaders(
                                raw,
                                f'{label}#SLLZ@{pos:#x}',
                                need=False,
                            )
                            or []
                        )
                    pos = img.find(b'SLLZ', pos + csz)
                    continue
        pos = img.find(b'SLLZ', pos + 4)
    return out
