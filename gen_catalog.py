#!/usr/bin/env python3
"""
Generate src/catalog_data_gen.c from the original JavaScript catalog files.

Parses renderer/src/data/catalog-*.js and emits C struct initializers for:
  - subscribed channels (from channels.js)
  - built-in catalog (videos + playlists per channel)

Usage:
  python3 gen_catalog.py [DATA_DIR] [OUTPUT]

DATA_DIR defaults to ../open-lecture-desktop/renderer/src/data and OUTPUT
defaults to src/catalog_data_gen.c beside this script.
"""

import os
import re
import sys
import json


ROOT = os.path.dirname(os.path.abspath(__file__))
DATA_DIR = (sys.argv[1] if len(sys.argv) > 1
            else os.path.join(ROOT, "..", "open-lecture-desktop", "renderer", "src", "data"))
OUTPUT = (sys.argv[2] if len(sys.argv) > 2
          else os.path.join(ROOT, "src", "catalog_data_gen.c"))


def c_str(s):
    """Escape a string for a C string literal."""
    if s is None:
        return '""'
    s = str(s)
    s = s.replace('\\', '\\\\')
    s = s.replace('"', '\\"')
    s = s.replace('\n', '\\n')
    return '"' + s + '"'


def c_owned(s):
    """Owned heap string for struct fields that are freed with g_free()."""
    return 'g_strdup(%s)' % c_str(s)


def extract_value(text, key):
    """Extract a JS object value for a key, handling nested objects/arrays."""
    # Find "key": ... and capture balanced value
    m = re.search(r'"%s"\s*:\s*' % re.escape(key), text)
    if not m:
        return None
    start = m.end()
    return parse_value(text, start)


def parse_value(text, pos):
    """Parse a JS value starting at pos. Returns (value, end_pos)."""
    # skip whitespace
    while pos < len(text) and text[pos] in ' \t\n\r':
        pos += 1
    if pos >= len(text):
        return None, pos
    c = text[pos]
    if c == '"':
        return parse_string(text, pos)
    if c == '{':
        return parse_object(text, pos)
    if c == '[':
        return parse_array(text, pos)
    if c == "'":
        return parse_string_single(text, pos)
    if c == '/' and pos + 1 < len(text) and text[pos+1] == '/':
        # line comment - skip to end of line, then continue
        end = text.find('\n', pos)
        if end == -1:
            end = len(text)
        return parse_value(text, end)
    if c == '/' and pos + 1 < len(text) and text[pos+1] == '*':
        end = text.find('*/', pos)
        if end == -1:
            return None, len(text)
        return parse_value(text, end + 2)
    # number / boolean / null / identifier
    m = re.match(r'[-+]?\d[\d\.]*|true|false|null|[A-Za-z_]\w*', text[pos:])
    if m:
        val = m.group(0)
        end = pos + m.end()
        if val == 'true':
            return True, end
        if val == 'false':
            return False, end
        if val == 'null':
            return None, end
        try:
            if '.' in val:
                return float(val), end
            return int(val), end
        except ValueError:
            return val, end
    return None, pos + 1


def parse_string(text, pos):
    """Parse a double-quoted JS string, handling escapes."""
    assert text[pos] == '"'
    pos += 1
    out = []
    while pos < len(text):
        c = text[pos]
        if c == '\\':
            pos += 1
            if pos < len(text):
                ec = text[pos]
                esc = {'n': '\n', 't': '\t', 'r': '\r', '"': '"', "'": "'", '\\': '\\', '/': '/'}.get(ec, ec)
                out.append(esc)
            pos += 1
        elif c == '"':
            pos += 1
            return ''.join(out), pos
        else:
            out.append(c)
            pos += 1
    return ''.join(out), pos


def parse_string_single(text, pos):
    assert text[pos] == "'"
    pos += 1
    out = []
    while pos < len(text):
        c = text[pos]
        if c == '\\':
            pos += 1
            if pos < len(text):
                out.append(text[pos])
            pos += 1
        elif c == "'":
            pos += 1
            return ''.join(out), pos
        else:
            out.append(c)
            pos += 1
    return ''.join(out), pos


def parse_object(text, pos):
    """Parse a JS object literal. Returns dict."""
    assert text[pos] == '{'
    pos += 1
    obj = {}
    while pos < len(text):
        # skip whitespace/comments
        while pos < len(text) and text[pos] in ' \t\n\r':
            pos += 1
        if pos >= len(text):
            break
        if text[pos] == '}':
            pos += 1
            return obj, pos
        if text[pos] == ',':
            pos += 1
            continue
        # key
        if text[pos] == '"':
            key, pos = parse_string(text, pos)
        elif text[pos] == "'":
            key, pos = parse_string_single(text, pos)
        else:
            m = re.match(r'[A-Za-z_]\w*', text[pos:])
            if m:
                key = m.group(0)
                pos += m.end()
            else:
                pos += 1
                continue
        # skip whitespace
        while pos < len(text) and text[pos] in ' \t\n\r':
            pos += 1
        if pos < len(text) and text[pos] == ':':
            pos += 1
        val, pos = parse_value(text, pos)
        obj[key] = val
    return obj, pos


def parse_array(text, pos):
    """Parse a JS array literal. Returns list."""
    assert text[pos] == '['
    pos += 1
    arr = []
    while pos < len(text):
        while pos < len(text) and text[pos] in ' \t\n\r':
            pos += 1
        if pos >= len(text):
            break
        if text[pos] == ']':
            pos += 1
            return arr, pos
        if text[pos] == ',':
            pos += 1
            continue
        val, pos = parse_value(text, pos)
        arr.append(val)
    return arr, pos


def strip_comments(text):
    """Remove line and block comments but keep string contents."""
    out = []
    i = 0
    n = len(text)
    while i < n:
        if text[i] == '"':
            # copy string
            out.append(text[i])
            i += 1
            while i < n:
                if text[i] == '\\' and i + 1 < n:
                    out.append(text[i]); out.append(text[i+1]); i += 2
                elif text[i] == '"':
                    out.append(text[i]); i += 1; break
                else:
                    out.append(text[i]); i += 1
        elif text[i] == "'":
            out.append(text[i]); i += 1
            while i < n:
                if text[i] == '\\' and i + 1 < n:
                    out.append(text[i]); out.append(text[i+1]); i += 2
                elif text[i] == "'":
                    out.append(text[i]); i += 1; break
                else:
                    out.append(text[i]); i += 1
        elif i + 1 < n and text[i] == '/' and text[i+1] == '/':
            nl = text.find('\n', i)
            if nl == -1:
                break
            i = nl + 1
        elif i + 1 < n and text[i] == '/' and text[i+1] == '*':
            end = text.find('*/', i)
            if end == -1:
                break
            i = end + 2
        else:
            out.append(text[i]); i += 1
    return ''.join(out)


def extract_constants(text):
    """Collect simple top-level `const NAME = "value";` declarations.

    The catalog files reference constants such as CHANNEL_ID and CHANNEL_NAME
    inside their video objects.  Without resolving them the generator emitted
    the literal identifiers, which is where the "CHANNEL_NAME" placeholders in
    the Logical Beliefs catalog came from.
    """
    consts = {}
    pattern = r'(?:^|\n)\s*const\s+([A-Za-z_]\w*)\s*=\s*("(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\')\s*;'
    for m in re.finditer(pattern, text):
        name, raw = m.group(1), m.group(2)
        if raw.startswith('"'):
            value, _ = parse_string(raw, 0)
        else:
            value, _ = parse_string_single(raw, 0)
        consts[name] = value
    return consts


def resolve_constants(value, consts):
    """Recursively replace identifier strings with their const values."""
    if isinstance(value, str):
        return consts.get(value, value)
    if isinstance(value, list):
        return [resolve_constants(v, consts) for v in value]
    if isinstance(value, dict):
        return {k: resolve_constants(v, consts) for k, v in value.items()}
    return value


def initials_for(name):
    """Derive two avatar initials from a channel name (UTF-8 safe)."""
    if not name:
        return '??'
    words = [w for w in re.split(r'[ _-]+', name) if w]
    out = []
    for word in words[:2]:
        for ch in word:
            if ch.isalnum():
                out.append(ch.upper())
                break
    return ''.join(out) or '??'


def parse_file(path):
    """Parse a catalog JS file and return (channel_id, channel_name, videos, playlists)."""
    with open(path, 'r', encoding='utf-8') as f:
        raw = f.read()
    text = strip_comments(raw)
    consts = extract_constants(text)

    # Find the export const XXX = { ... }
    # Locate the first top-level '{' after 'export const'
    m = re.search(r'export\s+const\s+\w+\s*=\s*\{', text)
    if not m:
        return None
    start = m.end() - 1  # position of '{'
    obj, _ = parse_object(text, start)
    return resolve_constants(obj, consts)


def is_placeholder_id(vid):
    return vid.startswith("placeholder_")


def generate_catalog_c(data_dir):
    # Load channels
    channels = []
    ch_path = os.path.join(data_dir, 'channels.js')
    if os.path.exists(ch_path):
        with open(ch_path, 'r', encoding='utf-8') as f:
            text = strip_comments(f.read())
        m = re.search(r'export\s+const\s+CODEBASE_SUBSCRIBED_CHANNELS\s*=\s*\[', text)
        if m:
            start = m.end() - 1
            arr, _ = parse_array(text, start)
            for item in arr:
                if isinstance(item, dict):
                    channels.append(item)

    channel_by_id = {ch.get('id'): ch for ch in channels if ch.get('id')}

    # Load per-channel catalogs
    catalogs = {}
    for fname in sorted(os.listdir(data_dir)):
        if fname.startswith('catalog-') and fname.endswith('.js'):
            obj = parse_file(os.path.join(data_dir, fname))
            if obj and isinstance(obj, dict):
                vids = obj.get('videos', [])
                pls = obj.get('playlists', [])
                # derive channel id
                cid = None
                cname = None
                if vids and isinstance(vids[0], dict):
                    cid = vids[0].get('channelId')
                    cname = vids[0].get('channelName')
                if not cid:
                    # try top-level channelId
                    cid = obj.get('channelId')
                catalogs[fname] = {
                    'channel_id': cid,
                    'channel_name': cname,
                    'videos': vids if isinstance(vids, list) else [],
                    'playlists': pls if isinstance(pls, list) else [],
                }

    lines = []
    lines.append('/**')
    lines.append(' * @file catalog_data_gen.c')
    lines.append(' * Auto-generated from renderer/src/data/catalog-*.js and channels.js')
    lines.append(' * DO NOT EDIT BY HAND — re-run gen_catalog.py to regenerate.')
    lines.append(' */')
    lines.append('#include "catalog.h"')
    lines.append('#include <string.h>')
    lines.append('')

    # ---------- subscribed channels ----------
    lines.append('/* ==================================================================== */')
    lines.append('/*  Subscribed channels (auto-generated from channels.js)             */')
    lines.append('/* ==================================================================== */')
    lines.append('GList *')
    lines.append('ft_catalog_get_subscribed_channels(void)')
    lines.append('{')
    lines.append('    GList *list = NULL;')
    for ch in channels:
        cid = ch.get('id', '')
        cname = ch.get('name', '')
        handle = ch.get('handle', '')
        acolor = ch.get('avatarColor', ch.get('avatar_color', 'bg-red-600'))
        initials = ch.get('initials', '??')
        subcount = ch.get('subscriberCount', ch.get('subscriber_count', ''))
        desc = ch.get('description', '')
        lines.append('    {')
        lines.append('        FtChannel *ch = g_new0(FtChannel, 1);')
        lines.append('        ch->id = %s;' % c_owned(cid))
        lines.append('        ch->url = %s;' % c_owned(ch.get('url', '')))
        lines.append('        ch->name = %s;' % c_owned(cname))
        lines.append('        ch->handle = %s;' % c_owned(handle))
        lines.append('        ch->avatar_color = %s;' % c_owned(acolor))
        lines.append('        ch->initials = %s;' % c_owned(initials))
        lines.append('        ch->subscriber_count = %s;' % c_owned(subcount))
        lines.append('        ch->description = %s;' % c_owned(desc))
        lines.append('        list = g_list_append(list, ch);')
        lines.append('    }')
    lines.append('    return list;')
    lines.append('}')
    lines.append('')

    # ---------- built-in catalog ----------
    lines.append('/* ==================================================================== */')
    lines.append('/*  Built-in catalog (auto-generated from catalog-*.js)               */')
    lines.append('/* ==================================================================== */')
    lines.append('GHashTable *')
    lines.append('ft_catalog_get_builtin_catalog(void)')
    lines.append('{')
    lines.append('    GHashTable *catalog = g_hash_table_new_full(g_str_hash, g_str_equal,')
    lines.append('                                                g_free, (GDestroyNotify)ft_catalog_free);')
    lines.append('')

    # Map channel id to the catalog entry we want to emit
    channel_order = [
        ('UCBA6OI6vEDK13jfoiuX694A', 'catalog-onnorokom.js'),
        ('UC8SDY8Wr6s6DIofumkZGfxg', 'catalog-alchemy.js'),
        ('logicalbeliefs1439', 'catalog-logicalbeliefs.js'),
        ('UCRmXGgiNjFfBs-t8LvF74Bw', 'catalog-onehour.js'),
    ]

    for cid, fname in channel_order:
        entry = catalogs.get(fname)
        if not entry:
            continue
        vids = entry['videos']
        pls = entry['playlists']
        entry_cid = entry.get('channel_id') or cid
        meta = channel_by_id.get(entry_cid, {})
        fallback_name = meta.get('name') or entry.get('channel_name')
        fallback_initials = meta.get('initials') or initials_for(fallback_name)
        fallback_color = meta.get('avatar_color', 'bg-red-600')
        video_by_id = {
            v.get('id'): v for v in vids
            if isinstance(v, dict) and v.get('id')
        }
        placeholders = {'CHANNEL_NAME', 'CHANNEL NAME', 'CHANNEL_ID', ''}
        lines.append('    {')
        lines.append('        FtCatalog *cat = ft_catalog_new(%s);' % c_str(cid))
        for v in vids:
            if not isinstance(v, dict):
                continue
            vid = v.get('id', '')
            if is_placeholder_id(vid):
                continue
            v_name = v.get('channelName')
            if not v_name or v_name in placeholders:
                v_name = fallback_name
            v_init = v.get('initials')
            if not v_init or v_init == '??':
                v_init = fallback_initials or initials_for(v_name)
            v_color = v.get('avatarColor') or fallback_color
            v_cid = v.get('channelId')
            if not v_cid or v_cid in placeholders:
                v_cid = entry_cid or cid
            lines.append('        {')
            lines.append('            FtVideo *v = ft_video_new();')
            lines.append('            v->id = %s;' % c_owned(v.get('id', '')))
            lines.append('            v->title = %s;' % c_owned(v.get('title', '')))
            lines.append('            v->duration = %s;' % c_owned(v.get('duration', '')))
            lines.append('            v->thumbnail = %s;' % c_owned(v.get('thumbnail', '')))
            lines.append('            v->channel_id = %s;' % c_owned(v_cid))
            lines.append('            v->channel_name = %s;' % c_owned(v_name))
            lines.append('            v->description = %s;' % c_owned(v.get('description', '')))
            lines.append('            v->avatar_color = %s;' % c_owned(v_color))
            lines.append('            v->initials = %s;' % c_owned(v_init))
            lines.append('            cat->videos = g_list_append(cat->videos, v);')
            lines.append('        }')
        for p in pls:
            if not isinstance(p, dict):
                continue
            pid = p.get('id', '')
            pl_name = p.get('channelName')
            if not pl_name or pl_name in placeholders:
                pl_name = fallback_name
            pl_vids = p.get('videos', [])
            # Older playlists omit channelName.  Inherit it from the first
            # child video so cards never fall back to a literal placeholder.
            if not pl_name and isinstance(pl_vids, list):
                for pvid in pl_vids:
                    child = video_by_id.get(str(pvid))
                    if child:
                        child_name = child.get('channelName')
                        if child_name and child_name not in placeholders:
                            pl_name = child_name
                            break
            pl_cid = p.get('channelId')
            if not pl_cid or pl_cid in placeholders:
                pl_cid = entry_cid or cid
            lines.append('        {')
            lines.append('            FtPlaylist *pl = ft_playlist_new();')
            lines.append('            pl->id = %s;' % c_owned(p.get('id', '')))
            lines.append('            pl->title = %s;' % c_owned(p.get('title', '')))
            lines.append('            pl->thumbnail = %s;' % c_owned(p.get('thumbnail', '')))
            lines.append('            pl->channel_id = %s;' % c_owned(pl_cid))
            lines.append('            pl->channel_name = %s;' % c_owned(pl_name))
            lines.append('            pl->video_count = %d;' % int(p.get('videoCount', 0) or 0))
            if isinstance(pl_vids, list):
                for pvid in pl_vids:
                    lines.append('            {')
                    lines.append('                FtVideo *pv = ft_video_new();')
                    lines.append('                pv->id = %s;' % c_owned(str(pvid)))
                    lines.append('                pl->videos = g_list_append(pl->videos, pv);')
                    lines.append('            }')
            lines.append('            cat->playlists = g_list_append(cat->playlists, pl);')
            lines.append('        }')
        lines.append('        g_hash_table_insert(catalog, g_strdup(cat->channel_id), cat);')
        lines.append('    }')
        lines.append('')

    lines.append('    return catalog;')
    lines.append('}')
    lines.append('')

    return '\n'.join(lines)


def main():
    c_code = generate_catalog_c(DATA_DIR)
    with open(OUTPUT, 'w', encoding='utf-8') as f:
        f.write(c_code)
    print('Wrote %s' % OUTPUT)
    # count
    n_vid = c_code.count('FtVideo *v = ft_video_new();')
    n_pl = c_code.count('FtPlaylist *pl = ft_playlist_new();')
    print('Generated videos: %d, playlists: %d' % (n_vid, n_pl))


if __name__ == '__main__':
    main()
