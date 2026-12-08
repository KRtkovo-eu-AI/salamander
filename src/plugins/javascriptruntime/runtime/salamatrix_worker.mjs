// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-08 | Pass panel delete and Shift+Delete to deletePaths. | JavaScript can wait for the file progress dialog with the other runtimes. | | Grok 4.7 |
// | 2026-12-03 | Expose reusable checksum hasher sessions to JavaScript extensions. | Same Files can hash many candidates without reloading the native provider. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Allow operation progress to hide transfer-only status text. | JavaScript exposes the per-session option with the same default as every runtime. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Expose the file-operation progress dialog. | JavaScript extensions can show the copy dialog with both bars, pause, and minimize. | | Grok 4.7 |
// | 2026-12-03 | Expose protected reads and file locks. | JavaScript extensions can hash a protected file and see who holds it. | | Grok 4.7 |
// | 2026-12-03 | Update and remove file-system rows by id. | JavaScript listings can refresh a panel without appending a second copy of every row. | | Grok 4.7 |
// | 2026-12-02 | Expose path file operations and icon lookup. | JavaScript extensions use the same host methods as the other runtimes. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
// | 2026-11-07 | Forward invocation Find phrase and flags through ui.viewer. | All Salamatrix runtimes must preserve Find context for shared viewers. | https://github.com/KRtkovo-eu-AI/salamander/issues/758 | openai/gpt-5.6-luna-pro |
// | 2026-11-06 | Normalize shared viewer options across all five workers. | Invalid optional fields are omitted consistently while valid chrome options preserve their types. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
/*
 * Salamatrix JavaScript worker bootstrap.
 *
 * This file deliberately has no third-party dependency.  It implements the
 * same bounded SMX1 line transport used by the Python, PowerShell, and PHP
 * workers and exposes the shared Salamander object model.  Registration of a
 * JavaScriptRuntime.SPL owns this worker and registers JavaScript.Node with
 * the Salamatrix runtime broker.
 */

import readline from "node:readline";
import path from "node:path";
import { pathToFileURL } from "node:url";

const MAX_FRAME_BYTES = 1024 * 1024;
let nextCallId = 1;
const pending = new Map();
const eventHandlers = new Map();

function writeFrame(type, id, payload) {
  const json = JSON.stringify(payload ?? {});
  const line = `SMX1\t${type}\t${id}\t${json}\n`;
  if (Buffer.byteLength(line, "utf8") > MAX_FRAME_BYTES) {
    throw new Error("SMX1 frame exceeds the provider limit");
  }
  process.stdout.write(line);
}

function parseFrame(line) {
  if (Buffer.byteLength(line, "utf8") > MAX_FRAME_BYTES) {
    throw new Error("SMX1 frame exceeds the provider limit");
  }
  const fields = line.split("\t");
  if (fields.length < 4 || fields[0] !== "SMX1") {
    throw new Error("invalid SMX1 frame");
  }
  const id = Number(fields[2]);
  if (!Number.isSafeInteger(id) || id < 0) {
    throw new Error("invalid SMX1 request id");
  }
  return { type: fields[1], id, payload: JSON.parse(fields.slice(3).join("\t")) };
}

function dispatchEvent(payload) {
  const name = payload?.event || payload?.name;
  const handlers = eventHandlers.get(name) || [];
  for (const handler of [...handlers]) {
    try {
      handler(payload?.payload ?? payload);
    } catch (_) {
      // An extension callback must not terminate the worker transport.
    }
  }
}

function handleFrame(line) {
  if (!line) return;
  let frame;
  try {
    frame = parseFrame(line);
  } catch (error) {
    writeFrame("error", 0, { message: String(error?.message || error) });
    return;
  }
  if (frame.type === "result" || frame.type === "error") {
    const waiter = pending.get(frame.id);
    if (!waiter) return;
    pending.delete(frame.id);
    if (frame.type === "error" || frame.payload?.ok === false) {
      waiter.reject(new Error(frame.payload?.error || "Salamatrix host call failed"));
    } else {
      waiter.resolve(frame.payload);
    }
    return;
  }
  if (frame.type === "event") {
    dispatchEvent(frame.payload || {});
    return;
  }
  if (frame.type === "hello") {
    writeFrame("ready", frame.id, { runtime: "JavaScript.Node", protocol: "SMX1" });
  }
}

function hostCall(method, params = {}) {
  const id = nextCallId++;
  return new Promise((resolve, reject) => {
    pending.set(id, { resolve, reject });
    try {
      writeFrame("call", id, { method, ...params });
    } catch (error) {
      pending.delete(id);
      reject(error);
    }
  });
}

class Dialog {
  constructor(title = "Salamander", options = {}) {
    this.id = null;
    this.title = title || "Salamander";
    this.options = options;
    this.changeHandlers = [];
  }

  async create() {
    const result = await hostCall("salamander.ui.dialog.create", {
      title: this.title,
      width: Number(this.options.width ?? 320),
      height: Number(this.options.height ?? 180),
      resizable: Boolean(this.options.resizable),
    });
    this.id = result.dialogId;
    return this;
  }

  async addControl(kind, controlId, text = "", layout = null, options = {}) {
    const payload = {
      dialogId: this.id,
      kind,
      controlId,
      text,
      readOnly: Boolean(options.readOnly),
      checked: Boolean(options.checked),
      dialogResult: Number(options.dialogResult || 0),
      keepOpen: Boolean(options.keepOpen),
      multiline: Boolean(options.multiline),
    };
    if (layout) {
      for (const name of ["x", "y", "width", "height"]) {
        if (layout[name] !== undefined && layout[name] !== null)
          payload[name] = Number(layout[name]);
      }
    }
    if (kind === "filepicker") {
      payload.filter = String(options.filter || "");
      payload.save = Boolean(options.save);
    }
    for (const name of ["styleFlags", "pathSeparator", "toolTip",
                        "actionOpen", "actionCommand", "actionHint",
                        "progress", "progressCurrent", "progressTotal",
                        "progressText", "indeterminateDuration",
                        "indeterminateInterval", "textColor",
                        "backgroundColor", "alignControlId", "buttonMask"]) {
      if (options[name] !== undefined && options[name] !== null)
        payload[name] = options[name];
    }
    return hostCall("salamander.ui.dialog.add", payload);
  }

  // Convenience methods mirror the Python, PowerShell, and PHP worker
  // facades. They all go through the same native Salamatrix.UI control
  // contract; addControl remains available for generated/dynamic UIs.
  async addLabel(controlId, text, layout = null) {
    return this.addControl("label", controlId, text, layout);
  }

  async addTextBox(controlId, text = "", readOnly = false,
                   multiline = false, layout = null) {
    return this.addControl("textbox", controlId, text, layout,
      { readOnly, multiline });
  }

  async addFolderPicker(controlId, path = "", layout = null) {
    return this.addControl("folderpicker", controlId, path, layout);
  }

  async addFilePicker(controlId, path = "", layout = null,
                      filter = "", save = false) {
    return this.addControl("filepicker", controlId, path, layout,
      { filter, save });
  }

  async addCheckBox(controlId, text, checked = false, layout = null) {
    return this.addControl("checkbox", controlId, text, layout, { checked });
  }

  async addRadioButton(controlId, text, checked = false, layout = null) {
    return this.addControl("radio", controlId, text, layout, { checked });
  }

  async addComboBox(controlId, text = "", layout = null) {
    return this.addControl("combobox", controlId, text, layout);
  }

  async addListView(controlId, layout = null) {
    return this.addControl("listview", controlId, "", layout);
  }

  async addTreeView(controlId, layout = null) {
    return this.addControl("treeview", controlId, "", layout);
  }

  async addTabControl(controlId, layout = null) {
    return this.addControl("tabcontrol", controlId, "", layout);
  }

  async addButton(controlId, text, dialogResult = 1,
                  keepOpen = false, layout = null) {
    return this.addControl("button", controlId, text, layout,
      { dialogResult, keepOpen });
  }

  async addItem(controlId, text, parentIndex = -1) {
    const result = await hostCall("salamander.ui.dialog.item", {
      dialogId: this.id,
      controlId,
      text,
      parentIndex,
    });
    return Number(result.itemCount || 0);
  }

  async addNode(controlId, text, parentIndex = -1) {
    return this.addItem(controlId, text, parentIndex);
  }

  async addTab(controlId, text) {
    return this.addItem(controlId, text, -1);
  }

  async addColumn(controlId, title, width = 180) {
    await hostCall("salamander.ui.dialog.column", {
      dialogId: this.id,
      controlId,
      title,
      width,
    });
  }

  async setSelectedIndex(controlId, index) {
    const result = await hostCall("salamander.ui.dialog.selection", {
      dialogId: this.id,
      controlId,
      index,
    });
    return Number(result.selectedIndex ?? -1);
  }

  async setValidation(controlId, required, message = "") {
    await hostCall("salamander.ui.dialog.validation", {
      dialogId: this.id,
      controlId,
      required,
      message,
    });
  }

  async clearItems(controlId) {
    await hostCall("salamander.ui.dialog.clearItems", {
      dialogId: this.id,
      controlId,
    });
  }

  onChange(handler) {
    const event = `salamander.ui.dialog.${this.id}.changed`;
    const handlers = eventHandlers.get(event) || [];
    if (typeof handler === "function") handlers.push(handler);
    eventHandlers.set(event, handlers);
    this.changeHandlers.push(handler);
    return hostCall("salamander.ui.dialog.events", {
      dialogId: this.id,
      enabled: true,
      event,
    }).then(() => this);
  }

  async show() {
    const result = await hostCall("salamander.ui.dialog.show", { dialogId: this.id });
    return result.result ?? result;
  }

  async showModal() {
    return this.show();
  }

  async get(controlId) {
    return hostCall("salamander.ui.dialog.get", {
      dialogId: this.id,
      controlId,
    });
  }

  async getValue(controlId) {
    return this.get(controlId);
  }

  async set(controlId, value) {
    await hostCall("salamander.ui.dialog.set", {
      dialogId: this.id,
      controlId,
      value,
    });
  }

  async setValue(controlId, value) {
    await this.set(controlId, value);
  }

  async close() {
    if (this.id === null) return;
    await hostCall("salamander.ui.dialog.destroy", { dialogId: this.id });
    this.id = null;
  }

  async destroy() {
    await this.close();
  }

  async offChange() {
    const event = `salamander.ui.dialog.${this.id}.changed`;
    await hostCall("salamander.ui.dialog.events", {
      dialogId: this.id,
      enabled: false,
      event,
    });
    this.changeHandlers.length = 0;
    eventHandlers.delete(event);
  }
}

class Progress {
  constructor(title = "Salamatrix", total = 0, options = {}) {
    this.title = title;
    this.total = total;
    this.options = options;
    this.id = null;
  }

  async create() {
    const result = await hostCall("salamander.ui.progress.create", {
      title: this.title,
      total: this.total,
      ...this.options,
    });
    this.id = result.progressId;
    return this;
  }

  async update(position, total = undefined, text = "", delayedPaint = true,
               position2 = undefined, total2 = undefined) {
    const payload = {
      progressId: this.id,
      position,
      text,
      delayedPaint,
    };
    if (total !== undefined && total !== null) payload.total = total;
    if (position2 !== undefined && position2 !== null) payload.position2 = position2;
    if (total2 !== undefined && total2 !== null) payload.total2 = total2;
    const result = await hostCall("salamander.ui.progress.update", payload);
    return result.continued !== false;
  }

  async step(amount = 1, delayedPaint = true) {
    const result = await hostCall("salamander.ui.progress.step", {
      progressId: this.id,
      amount,
      delayedPaint,
    });
    return result.continued !== false;
  }

  async setTotals(total, total2) {
    return hostCall("salamander.ui.progress.setTotals", {
      progressId: this.id,
      total,
      total2,
    });
  }

  async setPositions(position, position2, delayedPaint = true) {
    const result = await hostCall("salamander.ui.progress.setPositions", {
      progressId: this.id,
      position,
      position2,
      delayedPaint,
    });
    return result.continued !== false;
  }

  async setTitle(title) {
    return hostCall("salamander.ui.progress.setTitle", {
      progressId: this.id,
      title,
    });
  }

  async setCancelEnabled(enabled) {
    return hostCall("salamander.ui.progress.setCancelEnabled", {
      progressId: this.id,
      enabled,
    });
  }

  async isCancelled() {
    const result = await hostCall("salamander.ui.progress.cancelled", {
      progressId: this.id,
    });
    return result.cancelled === true;
  }

  async close() {
    if (this.id === null) return;
    await hostCall("salamander.ui.progress.close", { progressId: this.id });
    this.id = null;
  }
}

class OperationProgress {
  constructor(title = "Salamatrix", showStatus = true) {
    this.title = title;
    this.showStatus = Boolean(showStatus);
    this.id = null;
  }

  async create() {
    const result = await hostCall("salamander.ui.operationProgress.create", {
      title: this.title,
      showStatus: this.showStatus,
    });
    this.id = result.progressId;
    return this;
  }

  async update(source = "", options = {}) {
    const values = options && typeof options === "object" ? options : {};
    const result = await hostCall("salamander.ui.operationProgress.update", {
      progressId: this.id,
      source: String(source ?? ""),
      fileDone: Number(values.fileDone ?? 0),
      fileTotal: Number(values.fileTotal ?? 0),
      totalDone: Number(values.totalDone ?? 0),
      totalSize: Number(values.totalSize ?? 0),
      operation: String(values.operation ?? ""),
      preposition: String(values.preposition ?? ""),
      target: String(values.target ?? ""),
      status: String(values.status ?? ""),
    });
    return result.continued !== false;
  }

  async isPaused() {
    const result = await hostCall("salamander.ui.operationProgress.paused", {
      progressId: this.id,
    });
    return result.paused === true;
  }

  async isCancelled() {
    const result = await hostCall("salamander.ui.operationProgress.cancelled", {
      progressId: this.id,
    });
    return result.cancelled === true;
  }

  async close() {
    if (this.id === null) return;
    await hostCall("salamander.ui.operationProgress.close", { progressId: this.id });
    this.id = null;
  }
}

const ui = {
  progress: async (title = "Salamatrix", total = 0, options = {}) =>
    new Progress(title, total, options).create(),
  operationProgress: async (title = "Salamatrix", showStatus = true) =>
    new OperationProgress(title, showStatus).create(),
  messageBox: (message, title = "Salamander", buttons = "OK",
               icon = "Information") =>
    hostCall("salamander.ui.messageBox", {
      message, title, buttons, icon,
    }).then((result) => Number(result.result || 0)),
  notify: (message, title = "Salamander", timeoutMs = 5000) =>
    hostCall("salamander.ui.notify", {
      message, title, timeoutMs: Math.max(0, Number(timeoutMs)),
    }).then((result) => result.shown === true),
  controls: () => hostCall("salamander.ui.controls")
    .then((result) => result.shown === true),
  fileProperties: (path) => hostCall("salamander.ui.fileProperties", {
    path: String(path),
  }),
  viewer: (path, options = {}) => {
    const opts = typeof options === "string" ? { renderer: options }
      : options && typeof options === "object" && !Array.isArray(options) ? options : {};
    const payload = {
      path: String(path),
      renderer: typeof opts.renderer === "string" && opts.renderer ? opts.renderer : "auto",
    };
    if (typeof opts.title === "string" && opts.title) payload.title = opts.title;
    if (typeof opts.documentName === "string" && opts.documentName) payload.documentName = opts.documentName;
    if (typeof Salamander.invocation?.searchPhrase === "string" && Salamander.invocation.searchPhrase) {
      payload.searchPhrase = Salamander.invocation.searchPhrase;
      if (Number.isInteger(Salamander.invocation.searchFlags) && Salamander.invocation.searchFlags >= 0)
        payload.searchFlags = Salamander.invocation.searchFlags;
    }
    const window = opts.window && typeof opts.window === "object" && !Array.isArray(opts.window)
      ? opts.window : opts;
    for (const key of ["left", "top", "width", "height", "showCmd"]) {
      const value = window[key];
      if (typeof value === "number" && Number.isInteger(value) && value >= -2147483648 && value <= 2147483647)
        payload[key] = value;
    }
    if (typeof window.alwaysOnTop === "boolean") payload.alwaysOnTop = window.alwaysOnTop;
    return hostCall("salamander.ui.viewer.open", payload)
      .then((result) => result.opened === true);
  },
  uptime: () => hostCall("salamander.host.uptime")
    .then((result) => String(result.milliseconds)),
  inputBox: (prompt, initial = "", title = "Salamander") =>
    hostCall("salamander.ui.inputBox", { prompt, title, initial }),
  pickFile: (options = {}) => hostCall("salamander.ui.pickFile", options),
  pickFolder: (options = {}) => hostCall("salamander.ui.pickFolder", options),
  dialog: (title, options = {}) => new Dialog(title, options),
};

class Side {
  constructor(name) {
    this.name = name;
  }

  activeTab() {
    return hostCall("salamander.sides.activeTab", { side: this.name });
  }

  context() {
    return hostCall("salamander.sides.context", { side: this.name });
  }

  tabs() {
    return hostCall("salamander.sides.tabs", { side: this.name })
      .then((result) => result.tabs || []);
  }

  activateTab(tabId, focus = true) {
    return hostCall("salamander.sides.activateTab", {
      tabId: String(tabId), focus,
    }).then((result) => result.activated === true);
  }

  changePath(path) {
    return hostCall("salamander.sides.changePath", {
      side: this.name, path,
    });
  }

  refresh(force = false, focusFirstNewItem = false) {
    return hostCall("salamander.sides.refresh", {
      side: this.name, force, focusFirstNewItem,
    }).then((result) => result.ok === true);
  }

  selectItem(index, select = true, repaint = true) {
    return hostCall("salamander.sides.selectItem", {
      side: this.name, index: Number(index), select, repaint,
    }).then((result) => result.changed === true);
  }

  selectAll(select = true, repaint = true) {
    return hostCall("salamander.sides.selectAll", {
      side: this.name, select, repaint,
    }).then((result) => result.changed === true);
  }

  focusItem(index, partVisible = true) {
    return hostCall("salamander.sides.focusItem", {
      side: this.name, index: Number(index), partVisible,
    }).then((result) => result.changed === true);
  }
  createTab(path = null, index = undefined) {
    const args = { side: this.name, path };
    if (index !== undefined) args.index = Number(index);
    return hostCall("salamander.sides.createTab", args);
  }
  closeTab(tabId) {
    return hostCall("salamander.sides.closeTab", { tabId: String(tabId) })
      .then((result) => result.ok === true);
  }
  reorderTab(tabId, index) {
    return hostCall("salamander.sides.reorderTab", {
      tabId: String(tabId), index: Number(index),
    }).then((result) => result.ok === true);
  }
  moveTab(tabId, side = this.name, index = undefined) {
    const args = { tabId: String(tabId), side };
    if (index !== undefined) args.index = Number(index);
    return hostCall("salamander.sides.moveTab", args)
      .then((result) => result.ok === true);
  }
  setDetached(detached) {
    return hostCall("salamander.sides.setDetached", { detached: !!detached })
      .then((result) => result.ok === true);
  }
}

const fileOperations = {};
for (const operation of ["rename", "copy", "move", "delete",
                         "createDirectory", "refresh", "properties"]) {
  fileOperations[operation] = () =>
    hostCall(`salamander.fileOperations.${operation}`).then(
      (result) => result.result);
}
function asPathList(paths) {
  if (Array.isArray(paths)) return paths.map((path) => String(path));
  return [String(paths)];
}
fileOperations.copyPaths = (paths, destination) =>
  hostCall("salamander.fileOperations.copyPaths", {
    paths: asPathList(paths), destination: String(destination),
  });
fileOperations.movePaths = (paths, destination) =>
  hostCall("salamander.fileOperations.movePaths", {
    paths: asPathList(paths), destination: String(destination),
  });
fileOperations.deletePaths = (paths, permanent = false, panelDelete = false, invertRecycleBin = false) => {
  const payload = { paths: asPathList(paths), permanent: !!permanent };
  if (panelDelete) {
    payload.panelDelete = true;
    payload.invertRecycleBin = !!invertRecycleBin;
  }
  return hostCall("salamander.fileOperations.deletePaths", payload);
};
fileOperations.renamePath = (path, newName) => {
  const payload = { path: String(path) };
  if (newName != null) payload.newName = String(newName);
  return hostCall("salamander.fileOperations.renamePath", payload);
};
fileOperations.createDirectoryPath = (path) =>
  hostCall("salamander.fileOperations.createDirectoryPath", { path: String(path) });

const files = {
  locks: (path) => hostCall("salamander.files.locks", { path: String(path) }),
  beginElevatedRead: (roots) => hostCall("salamander.files.beginElevatedRead", {
    roots: Array.isArray(roots) ? roots.map((root) => String(root)) : [String(roots)],
  }),
  endElevatedRead: () => hostCall("salamander.files.endElevatedRead", {}),
  list: (path, offset = 0, limit = 100) => hostCall("salamander.files.list", {
    path: String(path),
    offset: Number(offset),
    limit: Number(limit),
  }),
  hash: (path) => hostCall("salamander.files.hash", { path: String(path) }),
};
const checksum = {
  algorithms: () => hostCall("salamander.checksum.algorithms", {}),
  hashFile: (path, algorithms = ["SHA256"], options = {}) => {
    const values = {
      path: String(path),
      algorithms: Array.isArray(algorithms)
        ? algorithms.map((name) => String(name))
        : [String(algorithms)],
    };
    for (const key of ["operation", "status", "target", "totalDone", "totalSize", "cancelPath", "cancelStorageKey"]) {
      if (options && Object.prototype.hasOwnProperty.call(options, key)) values[key] = options[key];
    }
    return hostCall("salamander.checksum.hashFile", values);
  },
  createHasher: (algorithms = ["SHA256"]) => hostCall("salamander.checksum.createHasher", {
    algorithms: Array.isArray(algorithms)
      ? algorithms.map((name) => String(name))
      : [String(algorithms)],
  }).then((response) => String(response.hasherId)),
  hashFileWithSession: (hasherId, path, options = {}) => {
    const values = { hasherId: String(hasherId), path: String(path) };
    for (const key of ["operation", "status", "target", "totalDone", "totalSize", "cancelPath", "cancelStorageKey"]) {
      if (options && Object.prototype.hasOwnProperty.call(options, key)) values[key] = options[key];
    }
    return hostCall("salamander.checksum.hashFileWithSession", values);
  },
  destroyHasher: (hasherId) => hostCall("salamander.checksum.destroyHasher", { hasherId: String(hasherId) }),
};
const icons = {
  lookup(paths, size = 16, fallback = true) {
    const payload = { size: Number(size), fallback: !!fallback };
    if (Array.isArray(paths)) payload.paths = paths.map((path) => String(path));
    else payload.path = String(paths);
    return hostCall("salamander.icons.lookup", payload);
  },
};

const subscriptions = new Map();
const events = {
  async subscribe(name, handler) {
    const handlers = eventHandlers.get(name) || [];
    if (typeof handler === "function") handlers.push(handler);
    eventHandlers.set(name, handlers);
    const result = await hostCall("salamander.events.subscribe", { event: name });
    subscriptions.set(String(result.subscriptionId), name);
    return String(result.subscriptionId);
  },
  async unsubscribe(subscriptionId) {
    const id = String(subscriptionId);
    await hostCall("salamander.events.unsubscribe", { subscriptionId: id });
    const name = subscriptions.get(id);
    subscriptions.delete(id);
    if (name) eventHandlers.delete(name);
  },
};

const Salamander = {
  commandId: "",
  command_id: "",
  commandHandler: "",
  command_handler: "",
  invocation: {},
  ui,
  commands: {
    execute: (commandId) => hostCall(
      "salamander.commands.execute", { commandId }
    ).then((result) => result.result),
    register: (commandId, title, pluginMenu = true, contextMenu = false,
               hotKey = 0, toolbar = false, handler = "", enabled = true,
               visible = true) =>
      hostCall("salamander.commands.register", {
        commandId, title, pluginMenu, contextMenu, hotKey: Number(hotKey),
        toolbar, handler, enabled: Boolean(enabled), visible: Boolean(visible),
      }).then((result) => result.registered === true),
    unregister: (commandId) => hostCall("salamander.commands.unregister", {
      commandId,
    }).then((result) => result.unregistered === true),
    setState: (commandId, enabled = undefined, visible = undefined) => {
      const payload = { commandId };
      if (enabled !== undefined) payload.enabled = Boolean(enabled);
      if (visible !== undefined) payload.visible = Boolean(visible);
      return hostCall("salamander.commands.setState", payload)
        .then((result) => result.updated === true);
    },
  },
  fileOperations,
  file_operations: fileOperations,
  files,
  checksum,
  icons,
  fileSystem: {
    addItem: (id, name, options = {}) => hostCall(
      "salamander.fileSystem.addItem", { id, name, ...options }
    ).then((result) => result.added === true),
    addItems: (items) => hostCall(
      "salamander.fileSystem.addItems", { items }
    ).then((result) => Number(result.addedCount || 0)),
    updateItem: (id, name, options = {}) => hostCall(
      "salamander.fileSystem.updateItem", { id, name, ...options }
    ).then((result) => result.updated === true || result.added === true),
    updateItems: (items) => hostCall(
      "salamander.fileSystem.updateItems", { items }
    ).then((result) => Number(result.updatedCount || 0) + Number(result.addedCount || 0)),
    removeItem: (id) => hostCall(
      "salamander.fileSystem.removeItem", { id }
    ).then((result) => result.removed === true),
    removeItems: (ids) => hostCall(
      "salamander.fileSystem.removeItems", { ids }
    ).then((result) => Number(result.removedCount || 0)),
  },
  file_system: {
    add_item: (id, name, options = {}) => hostCall(
      "salamander.fileSystem.addItem", { id, name, ...options }
    ).then((result) => result.added === true),
    add_items: (items) => hostCall(
      "salamander.fileSystem.addItems", { items }
    ).then((result) => Number(result.addedCount || 0)),
    update_item: (id, name, options = {}) => hostCall(
      "salamander.fileSystem.updateItem", { id, name, ...options }
    ).then((result) => result.updated === true || result.added === true),
    update_items: (items) => hostCall(
      "salamander.fileSystem.updateItems", { items }
    ).then((result) => Number(result.updatedCount || 0) + Number(result.addedCount || 0)),
    remove_item: (id) => hostCall(
      "salamander.fileSystem.removeItem", { id }
    ).then((result) => result.removed === true),
    remove_items: (ids) => hostCall(
      "salamander.fileSystem.removeItems", { ids }
    ).then((result) => Number(result.removedCount || 0)),
  },
  sides: {
    activeTab: (side = "source") =>
      hostCall("salamander.sides.activeTab", { side }),
    context: (side = "source") =>
      hostCall("salamander.sides.context", { side }),
    tabs: (side = "source") =>
      hostCall("salamander.sides.tabs", { side })
        .then((result) => result.tabs || []),
    activateTab: (tabId, focus = true) =>
      hostCall("salamander.sides.activateTab", {
        tabId: String(tabId), focus,
      }).then((result) => result.activated === true),
    changePath: (path, side = "source") =>
      hostCall("salamander.sides.changePath", { side, path }),
    refresh: (side = "source", force = false,
              focusFirstNewItem = false) =>
      hostCall("salamander.sides.refresh", {
        side, force, focusFirstNewItem,
      }).then((result) => result.ok === true),
    selectItem: (index, select = true, side = "source", repaint = true) =>
      hostCall("salamander.sides.selectItem", {
        side, index: Number(index), select, repaint,
      }).then((result) => result.changed === true),
    selectAll: (select = true, side = "source", repaint = true) =>
      hostCall("salamander.sides.selectAll", {
        side, select, repaint,
      }).then((result) => result.changed === true),
    focusItem: (index, side = "source", partVisible = true) =>
      hostCall("salamander.sides.focusItem", {
        side, index: Number(index), partVisible,
      }).then((result) => result.changed === true),
    createTab: (side = "source", path = null, index = undefined) => {
      const args = { side, path };
      if (index !== undefined) args.index = Number(index);
      return hostCall("salamander.sides.createTab", args);
    },
    closeTab: (tabId) => hostCall("salamander.sides.closeTab", {
      tabId: String(tabId),
    }).then((result) => result.ok === true),
    reorderTab: (tabId, index) => hostCall("salamander.sides.reorderTab", {
      tabId: String(tabId), index: Number(index),
    }).then((result) => result.ok === true),
    moveTab: (tabId, side = "source", index = undefined) => {
      const args = { tabId: String(tabId), side };
      if (index !== undefined) args.index = Number(index);
      return hostCall("salamander.sides.moveTab", args)
        .then((result) => result.ok === true);
    },
    setDetached: (detached) => hostCall("salamander.sides.setDetached", {
      detached: Boolean(detached),
    }).then((result) => result.ok === true),
  },
  leftSide: new Side("left"),
  rightSide: new Side("right"),
  sourceSide: new Side("source"),
  targetSide: new Side("target"),
  left_side: new Side("left"),
  right_side: new Side("right"),
  source_side: new Side("source"),
  target_side: new Side("target"),
  storage: {
    get: (key, defaultValue = null) => hostCall(
      "salamander.storage.get", { key }
    ).then((result) => {
      const type = result?.type;
      return type === "string" || type === "integer" || type === "boolean"
        ? result.value
        : defaultValue;
    }),
    set: (key, value) => hostCall(
      "salamander.storage.set", { key, value }
    ).then(() => undefined),
    remove: (key) => hostCall(
      "salamander.storage.remove", { key }
    ).then((result) => result.removed === true),
    clear: () => hostCall("salamander.storage.clear").then(
      (result) => result.ok === true
    ),
    schema: () => hostCall("salamander.storage.schema", {}).then(
      (result) => result.settings || []
    ),
    keys: () => hostCall("salamander.storage.keys", {}).then(
      (result) => Array.isArray(result?.keys) ? result.keys : []
    ),
  },
  clipboard: {
    copyText: (text, showEcho = false) => hostCall(
      "salamander.clipboard.copyText", { text, showEcho }
    ).then((result) => result.copied === true),
  },
  runtimes: {
    list: async () => (await hostCall("salamander.runtimes.list")).runtimes || [],
  },
  application: {
    language: () => hostCall("salamander.host.language"),
    appearance: () => hostCall("salamander.host.appearance"),
  },
  events,
  ai: {
    api: (topic = null) => hostCall("salamander.ai.api", topic ? { topic } : {}),
    apiDescription: (topic = null) => hostCall("salamander.ai.api", topic ? { topic } : {}),
    generate: (prompt, options = {}) => hostCall("salamander.ai.generate", {
      prompt, ...options,
    }),
    preview: (prompt, options = {}) => hostCall("salamander.ai.preview", {
      prompt, ...options,
    }),
  },
};

const commandIdIndex = process.argv.indexOf("--command-id");
const commandId = commandIdIndex >= 0 ? process.argv[commandIdIndex + 1] || "" : "";
const commandHandlerIndex = process.argv.indexOf("--command-handler");
const commandHandler = commandHandlerIndex >= 0
  ? process.argv[commandHandlerIndex + 1] || "" : "";
Salamander.commandId = commandId;
Salamander.command_id = commandId;
Salamander.commandHandler = commandHandler;
Salamander.command_handler = commandHandler;
const invocationIndex = process.argv.indexOf("--invocation-json");
const invocationJson = invocationIndex >= 0
  ? process.argv[invocationIndex + 1] || "{}" : "{}";
const invocation = JSON.parse(invocationJson);
if (!invocation || Array.isArray(invocation) || typeof invocation !== "object") {
  throw new Error("--invocation-json must contain a JSON object");
}
Salamander.invocation = invocation;

globalThis.Salamander = Salamander;
globalThis.Salamatrix = { Salamander };

const input = readline.createInterface({ input: process.stdin, crlfDelay: Infinity });
input.on("line", handleFrame);
input.on("close", () => {
  for (const waiter of pending.values()) {
    waiter.reject(new Error("Salamatrix host closed the worker transport"));
  }
  pending.clear();
});

writeFrame("hello", 0, { runtime: "JavaScript.Node", protocol: "SMX1" });

const entryIndex = process.argv.indexOf("--entry");
const entryPoint = entryIndex >= 0 ? process.argv[entryIndex + 1] : null;
const oneShot = process.argv.includes("--one-shot");
if (entryPoint) {
  const resolvedEntry = path.resolve(entryPoint);
  import(pathToFileURL(resolvedEntry).href)
    .then(() => {
      if (oneShot) process.exit(0);
    })
    .catch((error) => {
      writeFrame("error", 0, { message: String(error?.stack || error) });
      if (oneShot) process.exit(1);
    });
}
