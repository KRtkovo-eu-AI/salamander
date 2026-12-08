# SPDX-FileCopyrightText: 2026 Open Salamander Authors
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-08 | Pass panel delete and Shift+Delete to delete_paths. | Python can wait for the file progress dialog with the other runtimes. | | Grok 4.7 |
# | 2026-12-03 | Expose reusable checksum hasher sessions to Python extensions. | Same Files can hash many candidates without reloading the native provider. | | openai/gpt-6-luna-pro |
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Allow operation progress to hide transfer-only status text. | Python exposes the per-session option with the same default as every runtime. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Expose the file-operation progress dialog. | Python extensions can show the copy dialog with both bars, pause, and minimize. | | Grok 4.7 |
# | 2026-12-03 | Expose protected reads and file locks. | Python extensions can hash a protected file and see who holds it. | | Grok 4.7 |
# | 2026-12-03 | Update and remove file-system rows by id. | Python listings can refresh a panel without appending a second copy of every row. | | Grok 4.7 |
# | 2026-12-02 | Expose path file operations and icon lookup. | Python extensions use the same host methods as the other runtimes. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
# | 2026-11-07 | Forward invocation Find phrase and flags through ui.viewer. | All Salamatrix runtimes must preserve Find context for shared viewers. | https://github.com/KRtkovo-eu-AI/salamander/issues/758 | openai/gpt-5.6-luna-pro |
# | 2026-11-06 | Normalize shared viewer options across all five workers. | Invalid optional fields are omitted consistently while valid chrome options preserve their types. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
# | 2026-11-06 | Accept title and window geometry for ui.viewer. | Keep Salamatrix runtime viewer options in parity. |  | Composer |
"""Small standard-library Salamatrix worker for Python extensions.

The host starts this file instead of the extension entry point for persistent
workers.  It deliberately has no Salamander-specific native dependency: the
same SMX1 messages are usable by every supported language runtime.
"""

from __future__ import annotations

import argparse
import json
import runpy
import sys
from typing import Any, Callable, Dict, Optional


MAX_FRAME_BYTES = 1024 * 1024


class _Transport:
    def __init__(self) -> None:
        self._next_id = 1
        self._event_handlers: Dict[str, list[Callable[[dict], None]]] = {}
        self._subscriptions: Dict[str, str] = {}

    def _write(self, kind: str, request_id: int, payload: dict) -> None:
        body = json.dumps(payload, separators=(",", ":"), ensure_ascii=False)
        frame = f"SMX1\t{kind}\t{request_id}\t{body}\n".encode("utf-8")
        if len(frame) > MAX_FRAME_BYTES:
            raise RuntimeError("SMX1 frame exceeds the 1 MiB limit")
        sys.stdout.buffer.write(frame)
        sys.stdout.buffer.flush()

    def _read(self) -> tuple[str, int, dict]:
        line = sys.stdin.buffer.readline(MAX_FRAME_BYTES + 1)
        if not line:
            raise EOFError("Salamander host closed the worker channel")
        if len(line) > MAX_FRAME_BYTES or not line.endswith(b"\n"):
            raise RuntimeError("invalid or oversized SMX1 frame")
        line = line.rstrip(b"\r\n")
        parts = line.split(b"\t", 3)
        if len(parts) != 4 or parts[0] != b"SMX1":
            raise RuntimeError("invalid SMX1 frame header")
        try:
            request_id = int(parts[2].decode("ascii"), 10)
            payload = json.loads(parts[3].decode("utf-8"))
        except (ValueError, UnicodeDecodeError, json.JSONDecodeError) as exc:
            raise RuntimeError("invalid SMX1 frame payload") from exc
        if not isinstance(payload, dict):
            raise RuntimeError("SMX1 payload must be a JSON object")
        return parts[1].decode("ascii"), request_id, payload

    def _dispatch_event(self, payload: dict) -> None:
        name = payload.get("event")
        for callback in list(self._event_handlers.get(name, [])):
            callback(payload)

    def call(self, method: str, **arguments: Any) -> dict:
        request_id = self._next_id
        self._next_id += 1
        payload = {"method": method}
        payload.update(arguments)
        self._write("call", request_id, payload)
        while True:
            kind, response_id, response = self._read()
            if kind == "event":
                self._dispatch_event(response)
                continue
            if response_id != request_id:
                continue
            if kind == "error":
                raise RuntimeError(response.get("error", "host call failed"))
            if kind != "result":
                raise RuntimeError(f"unexpected SMX1 response: {kind}")
            if response.get("ok") is False:
                raise RuntimeError(response.get("error", "host call failed"))
            return response

    def handshake(self) -> None:
        self._write("hello", 0, {"protocol": 1, "runtime": "python"})
        while True:
            kind, request_id, response = self._read()
            if kind == "event":
                self._dispatch_event(response)
            elif kind == "result" and request_id == 0:
                if response.get("ok") is False:
                    raise RuntimeError("Salamander host rejected the worker")
                return

    def run_event_loop(self) -> None:
        while True:
            kind, _, payload = self._read()
            if kind == "event":
                self._dispatch_event(payload)
            elif kind == "shutdown":
                return


class _Commands:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def execute(self, command_id: str) -> str:
        return self._transport.call(
            "salamander.commands.execute", commandId=command_id
        ).get("result", "error")

    def register(self, command_id: str, title: str,
                 plugin_menu: bool = True, context_menu: bool = False,
                 hot_key: int = 0, toolbar: bool = False,
                 handler: str = "", enabled: bool = True,
                 visible: bool = True) -> bool:
        result = self._transport.call(
            "salamander.commands.register", commandId=command_id,
            title=title, pluginMenu=plugin_menu, contextMenu=context_menu,
            hotKey=int(hot_key), toolbar=toolbar, handler=handler,
            enabled=bool(enabled), visible=bool(visible)
        )
        return bool(result.get("registered", False))

    def unregister(self, command_id: str) -> bool:
        result = self._transport.call(
            "salamander.commands.unregister", commandId=command_id
        )
        return bool(result.get("unregistered", False))

    def set_state(self, command_id: str, enabled: Optional[bool] = None,
                  visible: Optional[bool] = None) -> bool:
        arguments: Dict[str, Any] = {"commandId": command_id}
        if enabled is not None:
            arguments["enabled"] = bool(enabled)
        if visible is not None:
            arguments["visible"] = bool(visible)
        result = self._transport.call(
            "salamander.commands.setState", **arguments
        )
        return bool(result.get("updated", False))


class _Storage:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def get(self, key: str, default: Any = None) -> Any:
        result = self._transport.call("salamander.storage.get", key=key)
        value_type = result.get("type")
        if value_type in ("string", "integer", "boolean"):
            return result.get("value", default)
        return default

    def set(self, key: str, value: Any) -> None:
        self._transport.call("salamander.storage.set", key=key, value=value)

    def remove(self, key: str) -> bool:
        return bool(self._transport.call(
            "salamander.storage.remove", key=key
        ).get("removed", False))

    def clear(self) -> bool:
        return bool(self._transport.call(
            "salamander.storage.clear"
        ).get("ok", False))

    def schema(self) -> list[dict[str, Any]]:
        return list(self._transport.call(
            "salamander.storage.schema"
        ).get("settings", []))

    def keys(self) -> list[dict[str, Any]]:
        result = self._transport.call("salamander.storage.keys")
        keys = result.get("keys") if isinstance(result, dict) else None
        return keys if isinstance(keys, list) else []


class _FileSystem:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def add_item(self, item_id: str, name: str, **options: Any) -> bool:
        payload = {"id": item_id, "name": name, **options}
        return bool(self._transport.call(
            "salamander.fileSystem.addItem", **payload).get("added"))

    def add_items(self, items: list[dict[str, Any]]) -> int:
        return int(self._transport.call(
            "salamander.fileSystem.addItems", items=items).get("addedCount", 0))

    def update_item(self, item_id: str, name: str, **options: Any) -> bool:
        payload = {"id": item_id, "name": name, **options}
        result = self._transport.call("salamander.fileSystem.updateItem", **payload)
        return bool(result.get("updated") or result.get("added"))

    def update_items(self, items: list[dict[str, Any]]) -> int:
        result = self._transport.call("salamander.fileSystem.updateItems", items=items)
        return int(result.get("updatedCount", 0)) + int(result.get("addedCount", 0))

    def remove_item(self, item_id: str) -> bool:
        return bool(self._transport.call(
            "salamander.fileSystem.removeItem", id=item_id).get("removed"))

    def remove_items(self, ids: list[str]) -> int:
        return int(self._transport.call(
            "salamander.fileSystem.removeItems", ids=list(ids)).get("removedCount", 0))


class _FileOperations:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def _run(self, operation: str) -> str:
        return self._transport.call(
            f"salamander.fileOperations.{operation}"
        ).get("result", "error")

    def rename(self) -> str:
        return self._run("rename")

    def copy(self) -> str:
        return self._run("copy")

    def move(self) -> str:
        return self._run("move")

    def delete(self) -> str:
        return self._run("delete")

    def create_directory(self) -> str:
        return self._run("createDirectory")

    def refresh(self) -> str:
        return self._run("refresh")

    def properties(self) -> str:
        return self._run("properties")

    @staticmethod
    def _paths(paths: Any) -> list[str]:
        if isinstance(paths, str):
            return [paths]
        return [str(path) for path in paths]

    def copy_paths(self, paths: Any, destination: str) -> dict:
        return self._transport.call(
            "salamander.fileOperations.copyPaths",
            paths=self._paths(paths), destination=destination)

    def move_paths(self, paths: Any, destination: str) -> dict:
        return self._transport.call(
            "salamander.fileOperations.movePaths",
            paths=self._paths(paths), destination=destination)

    def delete_paths(self, paths: Any, permanent: bool = False, panel_delete: bool = False,
                     invert_recycle_bin: bool = False) -> dict:
        payload: dict[str, Any] = {
            "paths": self._paths(paths),
            "permanent": bool(permanent),
        }
        if panel_delete:
            payload["panelDelete"] = True
            payload["invertRecycleBin"] = bool(invert_recycle_bin)
        return self._transport.call("salamander.fileOperations.deletePaths", **payload)

    def rename_path(self, path: str, new_name: Optional[str] = None) -> dict:
        payload: dict[str, Any] = {"path": path}
        if new_name is not None:
            payload["newName"] = new_name
        return self._transport.call(
            "salamander.fileOperations.renamePath", **payload)

    def create_directory_path(self, path: str) -> dict:
        return self._transport.call(
            "salamander.fileOperations.createDirectoryPath", path=path)


class _Files:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def locks(self, path: str) -> dict:
        return self._transport.call("salamander.files.locks", path=str(path))

    def begin_elevated_read(self, roots: Any) -> dict:
        if isinstance(roots, str):
            values = [roots]
        else:
            values = [str(root) for root in roots]
        return self._transport.call(
            "salamander.files.beginElevatedRead", roots=values)

    def end_elevated_read(self) -> dict:
        return self._transport.call("salamander.files.endElevatedRead")

    def list(self, path: str, offset: int = 0, limit: int = 100) -> dict:
        return self._transport.call(
            "salamander.files.list",
            path=str(path), offset=int(offset), limit=int(limit))

    def hash(self, path: str) -> dict:
        return self._transport.call("salamander.files.hash", path=str(path))


class _Checksum:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def algorithms(self) -> dict:
        return self._transport.call("salamander.checksum.algorithms")

    def hash_file(self, path: str, algorithms: Any = None,
                  **options: Any) -> dict:
        if algorithms is None:
            algorithms = ["SHA256"]
        if isinstance(algorithms, str):
            values = [algorithms]
        else:
            values = [str(name) for name in algorithms]
        payload: dict[str, Any] = {"path": str(path), "algorithms": values}
        for key in ("operation", "status", "target", "totalDone", "totalSize", "cancelPath", "cancelStorageKey"):
            if key in options:
                payload[key] = options[key]
        return self._transport.call("salamander.checksum.hashFile", **payload)


    def create_hasher(self, algorithms: Any = None) -> str:
        if algorithms is None:
            algorithms = ["SHA256"]
        if isinstance(algorithms, str):
            values = [algorithms]
        else:
            values = [str(name) for name in algorithms]
        response = self._transport.call(
            "salamander.checksum.createHasher", algorithms=values)
        return str(response["hasherId"])

    def hash_file_with_session(self, hasher_id: str, path: str,
                               **options: Any) -> dict:
        payload: dict[str, Any] = {
            "hasherId": str(hasher_id), "path": str(path)}
        for key in ("operation", "status", "target", "totalDone", "totalSize", "cancelPath", "cancelStorageKey"):
            if key in options:
                payload[key] = options[key]
        return self._transport.call(
            "salamander.checksum.hashFileWithSession", **payload)

    def destroy_hasher(self, hasher_id: str) -> None:
        self._transport.call(
            "salamander.checksum.destroyHasher", hasherId=str(hasher_id))


class _Icons:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def lookup(self, paths: Any, size: int = 16, fallback: bool = True) -> dict:
        payload: dict[str, Any] = {"size": int(size), "fallback": bool(fallback)}
        if isinstance(paths, str):
            payload["path"] = paths
        else:
            payload["paths"] = [str(path) for path in paths]
        return self._transport.call("salamander.icons.lookup", **payload)


class _Sides:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def active_tab(self, side: str = "source") -> dict:
        return self._transport.call("salamander.sides.activeTab", side=side)

    def context(self, side: str = "source") -> dict:
        return self._transport.call("salamander.sides.context", side=side)

    def tabs(self, side: str = "source") -> list[dict]:
        return self._transport.call("salamander.sides.tabs", side=side).get(
            "tabs", []
        )

    def activate_tab(self, tab_id: str, focus: bool = True) -> bool:
        return bool(self._transport.call(
            "salamander.sides.activateTab", tabId=str(tab_id), focus=focus
        ).get("activated", False))

    def change_path(self, path: str, side: str = "source") -> dict:
        return self._transport.call(
            "salamander.sides.changePath", side=side, path=path
        )

    def refresh(self, side: str = "source", force: bool = False,
                focus_first_new_item: bool = False) -> bool:
        return bool(self._transport.call(
            "salamander.sides.refresh", side=side, force=force,
            focusFirstNewItem=focus_first_new_item
        ).get("ok", False))

    def select_item(self, index: int, select: bool = True,
                    side: str = "source", repaint: bool = True) -> bool:
        return bool(self._transport.call(
            "salamander.sides.selectItem", side=side, index=int(index),
            select=select, repaint=repaint
        ).get("changed", False))

    def select_all(self, select: bool = True, side: str = "source",
                   repaint: bool = True) -> bool:
        return bool(self._transport.call(
            "salamander.sides.selectAll", side=side, select=select,
            repaint=repaint
        ).get("changed", False))

    def focus_item(self, index: int, side: str = "source",
                   part_visible: bool = True) -> bool:
        return bool(self._transport.call(
            "salamander.sides.focusItem", side=side, index=int(index),
            partVisible=part_visible
        ).get("changed", False))

    def create_tab(self, side: str = "source", path: Optional[str] = None,
                   index: Optional[int] = None) -> dict:
        args = {"side": side, "path": path}
        if index is not None:
            args["index"] = int(index)
        return self._transport.call("salamander.sides.createTab", **args)

    def close_tab(self, tab_id: str) -> bool:
        return bool(self._transport.call(
            "salamander.sides.closeTab", tabId=str(tab_id)).get("ok", False))

    def reorder_tab(self, tab_id: str, index: int) -> bool:
        return bool(self._transport.call(
            "salamander.sides.reorderTab", tabId=str(tab_id), index=int(index)
        ).get("ok", False))

    def move_tab(self, tab_id: str, side: str = "source",
                 index: Optional[int] = None) -> bool:
        args = {"tabId": str(tab_id), "side": side}
        if index is not None:
            args["index"] = int(index)
        return bool(self._transport.call(
            "salamander.sides.moveTab", **args).get("ok", False))

    def set_detached(self, detached: bool) -> bool:
        return bool(self._transport.call(
            "salamander.sides.setDetached", detached=bool(detached)
        ).get("ok", False))


class _Side:
    def __init__(self, sides: _Sides, name: str) -> None:
        self._sides = sides
        self._name = name

    def active_tab(self, side: Optional[str] = None) -> dict:
        return self._sides.active_tab(self._name if side is None else side)

    def context(self, side: Optional[str] = None) -> dict:
        return self._sides.context(self._name if side is None else side)

    def tabs(self) -> list[dict]:
        return self._sides.tabs(self._name)

    def activate_tab(self, tab_id: str, focus: bool = True) -> bool:
        return self._sides.activate_tab(tab_id, focus)

    def change_path(self, path: str) -> dict:
        return self._sides.change_path(path, self._name)

    def refresh(self, force: bool = False,
                focus_first_new_item: bool = False) -> bool:
        return self._sides.refresh(
            self._name, force, focus_first_new_item
        )

    def select_item(self, index: int, select: bool = True,
                    repaint: bool = True) -> bool:
        return self._sides.select_item(index, select, self._name, repaint)

    def select_all(self, select: bool = True, repaint: bool = True) -> bool:
        return self._sides.select_all(select, self._name, repaint)

    def focus_item(self, index: int, part_visible: bool = True) -> bool:
        return self._sides.focus_item(index, self._name, part_visible)

    def create_tab(self, path: Optional[str] = None,
                   index: Optional[int] = None) -> dict:
        return self._sides.create_tab(self._name, path, index)

    def close_tab(self, tab_id: str) -> bool:
        return self._sides.close_tab(tab_id)

    def reorder_tab(self, tab_id: str, index: int) -> bool:
        return self._sides.reorder_tab(tab_id, index)

    def move_tab(self, tab_id: str, side: str = "source",
                 index: Optional[int] = None) -> bool:
        return self._sides.move_tab(tab_id, side, index)

    def set_detached(self, detached: bool) -> bool:
        return self._sides.set_detached(detached)


class _UI:
    def __init__(self, transport: _Transport, invocation: Optional[dict] = None) -> None:
        self._transport = transport
        self._invocation = invocation or {}

    def message_box(self, message: str, title: str = "Salamander",
                    buttons: str = "OK", icon: str = "Information") -> int:
        return int(self._transport.call(
            "salamander.ui.messageBox", message=message, title=title,
            buttons=buttons, icon=icon
        ).get("result", 0))

    def notify(self, message: str, title: str = "Salamander",
               timeout_ms: int = 5000) -> bool:
        return bool(self._transport.call(
            "salamander.ui.notify", message=message, title=title,
            timeoutMs=max(0, int(timeout_ms))
        ).get("shown", False))

    def controls(self) -> bool:
        return bool(self._transport.call(
            "salamander.ui.controls"
        ).get("shown", False))

    def file_properties(self, path: str) -> dict:
        return self._transport.call(
            "salamander.ui.fileProperties", path=str(path))

    def viewer(self, path: str, renderer: Any = "auto") -> bool:
        options = renderer if isinstance(renderer, dict) else {"renderer": renderer}
        value = options.get("renderer")
        payload: Dict[str, Any] = {"path": str(path), "renderer": value if isinstance(value, str) and value else "auto"}
        for key in ("title", "documentName"):
            value = options.get(key)
            if key == "documentName" and value is None:
                value = options.get("document_name")
            if isinstance(value, str) and value:
                payload[key] = value
        search_phrase = self._invocation.get("searchPhrase")
        if isinstance(search_phrase, str) and search_phrase:
            payload["searchPhrase"] = search_phrase
            search_flags = self._invocation.get("searchFlags")
            if isinstance(search_flags, int) and not isinstance(search_flags, bool) and search_flags >= 0:
                payload["searchFlags"] = search_flags
        window = options.get("window") if isinstance(options.get("window"), dict) else options
        for key in ("left", "top", "width", "height", "showCmd"):
            value = window.get(key)
            if (isinstance(value, (int, float)) and not isinstance(value, bool)
                    and -2147483648 <= value <= 2147483647 and value == int(value)):
                payload[key] = int(value)
        if isinstance(window.get("alwaysOnTop"), bool):
            payload["alwaysOnTop"] = window["alwaysOnTop"]
        return self._transport.call("salamander.ui.viewer.open", **payload).get("opened") is True

    def uptime(self) -> str:
        return str(self._transport.call(
            "salamander.host.uptime"
        ).get("milliseconds", "0"))

    def input_box(self, prompt: str, title: str = "Salamander",
                  initial: str = "") -> dict:
        return self._transport.call(
            "salamander.ui.inputBox", prompt=prompt, title=title,
            initial=initial
        )

    def pick_file(self, save: bool = False, title: str = "",
                  filter: str = "", initial: str = "") -> dict:
        return self._transport.call(
            "salamander.ui.pickFile", save=save, title=title,
            filter=filter, initial=initial
        )

    def pick_folder(self, title: str = "", initial: str = "") -> dict:
        return self._transport.call(
            "salamander.ui.pickFolder", title=title, initial=initial
        )

    def progress(self, title: str = "Salamatrix", total: int = 0,
                 two_progress_bars: bool = False,
                 file_progress: bool = False,
                 cancel_enabled: bool = True,
                 total2: Optional[int] = None) -> "_Progress":
        arguments: dict = {
            "title": title, "total": int(total),
            "twoProgressBars": two_progress_bars,
            "fileProgress": file_progress,
            "cancelEnabled": cancel_enabled,
        }
        if total2 is not None:
            arguments["total2"] = int(total2)
        result = self._transport.call(
            "salamander.ui.progress.create", **arguments
        )
        return _Progress(self._transport, str(result["progressId"]))

    def operation_progress(self, title: str = "Salamatrix",
                           show_status: bool = True) -> "_OperationProgress":
        result = self._transport.call(
            "salamander.ui.operationProgress.create", title=title,
            showStatus=bool(show_status)
        )
        return _OperationProgress(self._transport, str(result["progressId"]))

    def dialog(self, title: str = "Salamander", width: int = 320,
               height: int = 180, resizable: bool = False) -> "_Dialog":
        result = self._transport.call(
            "salamander.ui.dialog.create", title=title,
            width=int(width), height=int(height), resizable=bool(resizable)
        )
        return _Dialog(self._transport, str(result["dialogId"]))


class _Progress:
    def __init__(self, transport: _Transport, progress_id: str) -> None:
        self._transport = transport
        self.progress_id = progress_id
        self._closed = False

    def update(self, position: int, total: Optional[int] = None,
               text: str = "", delayed_paint: bool = True,
               position2: Optional[int] = None,
               total2: Optional[int] = None) -> bool:
        arguments: dict = {
            "progressId": self.progress_id,
            "position": int(position),
            "text": text,
            "delayedPaint": delayed_paint,
        }
        if total is not None:
            arguments["total"] = int(total)
        if position2 is not None:
            arguments["position2"] = int(position2)
        if total2 is not None:
            arguments["total2"] = int(total2)
        return bool(self._transport.call(
            "salamander.ui.progress.update", **arguments
        ).get("continued", True))

    def set_totals(self, total: int, total2: int) -> None:
        self._transport.call(
            "salamander.ui.progress.setTotals", progressId=self.progress_id,
            total=int(total), total2=int(total2)
        )

    def set_positions(self, position: int, position2: int,
                      delayed_paint: bool = True) -> bool:
        return bool(self._transport.call(
            "salamander.ui.progress.setPositions", progressId=self.progress_id,
            position=int(position), position2=int(position2),
            delayedPaint=delayed_paint
        ).get("continued", True))

    def set_title(self, title: str) -> None:
        self._transport.call(
            "salamander.ui.progress.setTitle", progressId=self.progress_id,
            title=title
        )

    def set_cancel_enabled(self, enabled: bool) -> None:
        self._transport.call(
            "salamander.ui.progress.setCancelEnabled",
            progressId=self.progress_id, enabled=enabled
        )

    def step(self, amount: int = 1, delayed_paint: bool = True) -> bool:
        return bool(self._transport.call(
            "salamander.ui.progress.step", progressId=self.progress_id,
            amount=int(amount), delayedPaint=delayed_paint
        ).get("continued", True))

    def is_cancelled(self) -> bool:
        return bool(self._transport.call(
            "salamander.ui.progress.cancelled", progressId=self.progress_id
        ).get("cancelled", False))

    def close(self) -> None:
        if not self._closed:
            self._transport.call(
                "salamander.ui.progress.close", progressId=self.progress_id
            )
            self._closed = True

    def __enter__(self) -> "_Progress":
        return self

    def __exit__(self, exc_type, exc_value, traceback) -> None:
        self.close()


class _OperationProgress:
    def __init__(self, transport: _Transport, progress_id: str) -> None:
        self._transport = transport
        self.progress_id = progress_id
        self._closed = False

    def update(self, source: str = "", file_done: int = 0, file_total: int = 0,
               total_done: int = 0, total_size: int = 0, operation: str = "",
               preposition: str = "", target: str = "",
               status: str = "") -> bool:
        return bool(self._transport.call(
            "salamander.ui.operationProgress.update",
            progressId=self.progress_id, source=source,
            fileDone=int(file_done), fileTotal=int(file_total),
            totalDone=int(total_done), totalSize=int(total_size),
            operation=operation, preposition=preposition, target=target,
            status=status
        ).get("continued", True))

    def is_paused(self) -> bool:
        return bool(self._transport.call(
            "salamander.ui.operationProgress.paused", progressId=self.progress_id
        ).get("paused", False))

    def is_cancelled(self) -> bool:
        return bool(self._transport.call(
            "salamander.ui.operationProgress.cancelled", progressId=self.progress_id
        ).get("cancelled", False))

    def close(self) -> None:
        if not self._closed:
            self._transport.call(
                "salamander.ui.operationProgress.close", progressId=self.progress_id
            )
            self._closed = True

    def __enter__(self) -> "_OperationProgress":
        return self

    def __exit__(self, exc_type, exc_value, traceback) -> None:
        self.close()


class _Clipboard:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def copy_text(self, text: str, show_echo: bool = False) -> bool:
        return bool(self._transport.call(
            "salamander.clipboard.copyText", text=text,
            showEcho=show_echo
        ).get("copied", False))


class _Dialog:
    def __init__(self, transport: _Transport, dialog_id: str) -> None:
        self._transport = transport
        self.dialog_id = dialog_id

    def _add(self, kind: str, control_id: str, text: str = "", **kwargs) -> None:
        self._transport.call(
            "salamander.ui.dialog.add", dialogId=self.dialog_id,
            kind=kind, controlId=control_id, text=text, **kwargs
        )

    def add_control(self, kind: str, control_id: str, text: str = "",
                    read_only: bool = False, checked: bool = False,
                    dialog_result: int = 0,
                    layout: Optional[dict] = None,
                    keep_open: bool = False,
                    multiline: bool = False,
                    filter: str = "",
                    save: bool = False,
                    options: Optional[dict] = None) -> None:
        arguments: dict = {
            "readOnly": read_only,
            "checked": checked,
            "dialogResult": dialog_result,
            "keepOpen": keep_open,
            "multiline": multiline,
        }
        if layout is not None:
            for name in ("x", "y", "width", "height"):
                if name in layout:
                    arguments[name] = int(layout[name])
        if kind == "filepicker":
            arguments["filter"] = filter
            arguments["save"] = save
        if options:
            arguments.update(options)
        self._add(kind, control_id, text, **arguments)

    def set_validation(self, control_id: str, required: bool = False,
                       message: str = "") -> None:
        self._transport.call(
            "salamander.ui.dialog.validation", dialogId=self.dialog_id,
            controlId=control_id, required=required, message=message
        )

    def on_change(self, callback: Callable[[dict], None]) -> str:
        event_name = f"salamander.ui.dialog.{self.dialog_id}.changed"
        self._transport.call(
            "salamander.ui.dialog.events", dialogId=self.dialog_id,
            enabled=True, event=event_name
        )
        self._transport._event_handlers.setdefault(event_name, []).append(callback)
        return event_name

    def off_change(self, event_name: str = "") -> None:
        name = event_name or f"salamander.ui.dialog.{self.dialog_id}.changed"
        self._transport.call(
            "salamander.ui.dialog.events", dialogId=self.dialog_id,
            enabled=False, event=name
        )
        self._transport._event_handlers.pop(name, None)

    def add_label(self, control_id: str, text: str) -> None:
        self._add("label", control_id, text)

    def add_textbox(self, control_id: str, text: str = "",
                    read_only: bool = False, multiline: bool = False) -> None:
        self._add("textbox", control_id, text, readOnly=read_only,
                  multiline=multiline)

    def add_folder_picker(self, control_id: str, path: str = "") -> None:
        self._add("folderpicker", control_id, path)

    def add_file_picker(self, control_id: str, path: str = "",
                        layout: Optional[dict] = None, filter: str = "",
                        save: bool = False) -> None:
        self.add_control("filepicker", control_id, path, layout=layout,
                         filter=filter, save=save)

    def add_checkbox(self, control_id: str, text: str,
                     checked: bool = False) -> None:
        self._add("checkbox", control_id, text, checked=checked)

    def add_radio_button(self, control_id: str, text: str,
                         checked: bool = False) -> None:
        self._add("radio", control_id, text, checked=checked)

    def add_combo_box(self, control_id: str, text: str = "") -> None:
        self._add("combobox", control_id, text)

    def add_list_view(self, control_id: str) -> None:
        self._add("listview", control_id)

    def add_tree_view(self, control_id: str) -> None:
        self._add("treeview", control_id)

    def add_tab_control(self, control_id: str) -> None:
        self._add("tabcontrol", control_id)

    def add_item(self, control_id: str, text: str,
                 parent_index: int = -1) -> int:
        result = self._transport.call(
            "salamander.ui.dialog.item", dialogId=self.dialog_id,
            controlId=control_id, text=text, parentIndex=parent_index
        )
        return int(result.get("itemCount", 0))

    def add_column(self, control_id: str, title: str,
                   width: int = 180) -> None:
        self._transport.call(
            "salamander.ui.dialog.column", dialogId=self.dialog_id,
            controlId=control_id, title=title, width=int(width)
        )

    def set_selected_index(self, control_id: str, index: int) -> int:
        result = self._transport.call(
            "salamander.ui.dialog.selection", dialogId=self.dialog_id,
            controlId=control_id, index=int(index)
        )
        return int(result.get("selectedIndex", -1))

    def clear_items(self, control_id: str) -> None:
        self._transport.call(
            "salamander.ui.dialog.clearItems", dialogId=self.dialog_id,
            controlId=control_id
        )

    def add_button(self, control_id: str, text: str,
                   dialog_result: int = 1, keep_open: bool = False) -> None:
        self._add("button", control_id, text, dialogResult=dialog_result,
                  keepOpen=keep_open)

    def show(self) -> int:
        return int(self._transport.call(
            "salamander.ui.dialog.show", dialogId=self.dialog_id
        ).get("result", 0))

    def get(self, control_id: str) -> dict:
        return self._transport.call(
            "salamander.ui.dialog.get", dialogId=self.dialog_id,
            controlId=control_id
        )

    def set(self, control_id: str, value: str) -> None:
        self._transport.call(
            "salamander.ui.dialog.set", dialogId=self.dialog_id,
            controlId=control_id, value=value
        )

    def close(self) -> None:
        self._transport.call(
            "salamander.ui.dialog.destroy", dialogId=self.dialog_id
        )


class _AI:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def generate(self, prompt: str, context: Optional[dict] = None,
                 provider: Optional[str] = None, runtime: Optional[str] = None,
                 existing_script: Optional[str] = None,
                 feedback: Optional[str] = None) -> dict:
        arguments = {"prompt": prompt}
        if context is not None:
            arguments["context"] = context
        if provider is not None:
            arguments["provider"] = provider
        if runtime is not None:
            arguments["runtime"] = runtime
        if existing_script is not None:
            arguments["existingScript"] = existing_script
        if feedback is not None:
            arguments["feedback"] = feedback
        return self._transport.call("salamander.ai.generate", **arguments)

    def api(self, topic: Optional[str] = None) -> dict:
        arguments = {} if topic is None else {"topic": topic}
        return self._transport.call("salamander.ai.api", **arguments)

    def api_description(self, topic: Optional[str] = None) -> dict:
        return self.api(topic)

    def preview(self, prompt: str, context: Optional[dict] = None,
                provider: Optional[str] = None, runtime: Optional[str] = None,
                existing_script: Optional[str] = None,
                feedback: Optional[str] = None) -> dict:
        arguments = {"prompt": prompt}
        if context is not None:
            arguments["context"] = context
        if provider is not None:
            arguments["provider"] = provider
        if runtime is not None:
            arguments["runtime"] = runtime
        if existing_script is not None:
            arguments["existingScript"] = existing_script
        if feedback is not None:
            arguments["feedback"] = feedback
        return self._transport.call("salamander.ai.preview", **arguments)


class _Events:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def subscribe(self, event: str, callback: Callable[[dict], None]) -> str:
        result = self._transport.call("salamander.events.subscribe", event=event)
        subscription_id = str(result["subscriptionId"])
        self._transport._event_handlers.setdefault(event, []).append(callback)
        self._transport._subscriptions[subscription_id] = event
        return subscription_id

    def unsubscribe(self, subscription_id: str) -> None:
        self._transport.call(
            "salamander.events.unsubscribe", subscriptionId=subscription_id
        )
        event = self._transport._subscriptions.pop(subscription_id, None)
        if event is not None and event in self._transport._event_handlers:
            callbacks = self._transport._event_handlers[event]
            if callbacks:
                callbacks.pop(0)
            if not callbacks:
                self._transport._event_handlers.pop(event, None)


class _Runtimes:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def list(self) -> list:
        return self._transport.call("salamander.runtimes.list").get(
            "runtimes", []
        )


class _Application:
    def __init__(self, transport: _Transport) -> None:
        self._transport = transport

    def language(self) -> dict:
        return self._transport.call("salamander.host.language")

    def appearance(self) -> dict:
        return self._transport.call("salamander.host.appearance")


class _Salamander:
    def __init__(self, transport: _Transport, command_id: str = "",
                 command_handler: str = "", invocation: Optional[dict] = None) -> None:
        self.command_id = command_id
        self.command_handler = command_handler
        self.invocation = invocation or {}
        self.commands = _Commands(transport)
        self.storage = _Storage(transport)
        self.file_operations = _FileOperations(transport)
        self.files = _Files(transport)
        self.checksum = _Checksum(transport)
        self.icons = _Icons(transport)
        self.file_system = _FileSystem(transport)
        self.sides = _Sides(transport)
        self.ui = _UI(transport, self.invocation)
        self.clipboard = _Clipboard(transport)
        self.ai = _AI(transport)
        self.events = _Events(transport)
        self.runtimes = _Runtimes(transport)
        self.application = _Application(transport)
        self.left_side = _Side(self.sides, "left")
        self.right_side = _Side(self.sides, "right")
        self.source_side = _Side(self.sides, "source")
        self.target_side = _Side(self.sides, "target")


def main() -> int:
    parser = argparse.ArgumentParser(add_help=False)
    parser.add_argument("--entry", required=True)
    parser.add_argument("--command-id", default="")
    parser.add_argument("--command-handler", default="")
    parser.add_argument("--invocation-json", default="{}")
    parser.add_argument("--one-shot", action="store_true")
    args = parser.parse_args()
    transport = _Transport()
    transport.handshake()
    invocation = json.loads(args.invocation_json)
    if not isinstance(invocation, dict):
        raise ValueError("--invocation-json must contain a JSON object")
    globals_for_script = {
        "Salamander": _Salamander(
            transport, args.command_id, args.command_handler, invocation)
    }
    runpy.run_path(args.entry, init_globals=globals_for_script, run_name="__main__")
    if args.one_shot:
        return 0
    transport.run_event_loop()
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (BrokenPipeError, EOFError):
        raise SystemExit(0)
    except Exception as exc:  # keep worker failures visible to a CLI caller
        print(f"Salamatrix worker failed: {exc}", file=sys.stderr)
        raise SystemExit(1)
