<?php
// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-08 | Pass panel delete and Shift+Delete to deletePaths. | PHP can wait for the file progress dialog with the other runtimes. | | Grok 4.7 |
// | 2026-12-03 | Expose reusable checksum hasher sessions to PHP extensions. | Same Files can hash many candidates without reloading the native provider. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Allow operation progress to hide transfer-only status text. | PHP exposes the per-session option with the same default as every runtime. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Expose the file-operation progress dialog. | PHP extensions can show the copy dialog with both bars, pause, and minimize. | | Grok 4.7 |
// | 2026-12-03 | Expose protected reads and file locks. | PHP extensions can hash a protected file and see who holds it. | | Grok 4.7 |
// | 2026-12-03 | Update and remove file-system rows by id. | PHP listings can refresh a panel without appending a second copy of every row. | | Grok 4.7 |
// | 2026-12-02 | Expose path file operations and icon lookup. | PHP extensions use the same host methods as the other runtimes. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
// | 2026-11-07 | Forward invocation Find phrase and flags through ui.viewer. | All Salamatrix runtimes must preserve Find context for shared viewers. | https://github.com/KRtkovo-eu-AI/salamander/issues/758 | openai/gpt-5.6-luna-pro |
// | 2026-11-06 | Normalize shared viewer options across all five workers. | Invalid optional fields are omitted consistently while valid chrome options preserve their types. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
// | 2026-11-06 | Accept title and window geometry for viewer(). | Keep Salamatrix runtime viewer options in parity. |  | Composer |

const SALAMATRIX_MAX_FRAME_BYTES = 1048576;

function smx_send($kind, $id, $payload) {
    $json = json_encode($payload, JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES);
    $frame = "SMX1\t{$kind}\t{$id}\t{$json}\n";
    if (strlen($frame) > SALAMATRIX_MAX_FRAME_BYTES) throw new RuntimeException('SMX1 frame exceeds the 1 MiB limit');
    fwrite(STDOUT, $frame);
    fflush(STDOUT);
}

function smx_read() {
    $line = fgets(STDIN, SALAMATRIX_MAX_FRAME_BYTES + 2);
    if ($line === false) throw new RuntimeException('Salamander host closed the worker channel');
    if (strlen($line) > SALAMATRIX_MAX_FRAME_BYTES || substr($line, -1) !== "\n") throw new RuntimeException('Invalid or oversized SMX1 frame');
    $parts = explode("\t", rtrim($line, "\r\n"), 4);
    if (count($parts) !== 4 || $parts[0] !== 'SMX1') throw new RuntimeException('Invalid SMX1 frame');
    $payload = json_decode($parts[3], true);
    if (!is_array($payload)) throw new RuntimeException('Invalid SMX1 JSON payload');
    return array('kind' => $parts[1], 'id' => (int)$parts[2], 'payload' => $payload);
}

class SalamatrixClient {
    public $nextId = 1;
    public $handlers = array();
    public $subscriptions = array();

    public function dispatchEvent($payload) {
        $name = isset($payload['event']) ? $payload['event'] : '';
        if (!empty($this->handlers[$name])) foreach ($this->handlers[$name] as $handler) call_user_func($handler, $payload);
    }

    public function call($method, $arguments = array()) {
        $payload = array('method' => $method);
        foreach ($arguments as $key => $value) $payload[$key] = $value;
        $id = $this->nextId++;
        smx_send('call', $id, $payload);
        while (true) {
            $frame = smx_read();
            if ($frame['kind'] === 'event') { $this->dispatchEvent($frame['payload']); continue; }
            if ($frame['id'] !== $id) continue;
            if ($frame['kind'] === 'error' || (isset($frame['payload']['ok']) && !$frame['payload']['ok'])) throw new RuntimeException(isset($frame['payload']['error']) ? $frame['payload']['error'] : 'host call failed');
            if ($frame['kind'] !== 'result') throw new RuntimeException('Unexpected SMX1 response');
            return $frame['payload'];
        }
    }
}

class SalamatrixCommands {
    private $client; public function __construct($client) { $this->client = $client; }
    public function execute($id) { $r = $this->client->call('salamander.commands.execute', array('commandId' => $id)); return isset($r['result']) ? $r['result'] : 'error'; }
    public function register($id, $title, $pluginMenu = true, $contextMenu = false, $hotKey = 0, $toolbar = false, $handler = '', $enabled = true, $visible = true) { $r = $this->client->call('salamander.commands.register', array('commandId' => $id, 'title' => $title, 'pluginMenu' => $pluginMenu, 'contextMenu' => $contextMenu, 'hotKey' => (int)$hotKey, 'toolbar' => $toolbar, 'handler' => $handler, 'enabled' => (bool)$enabled, 'visible' => (bool)$visible)); return !empty($r['registered']); }
    public function unregister($id) { $r = $this->client->call('salamander.commands.unregister', array('commandId' => $id)); return !empty($r['unregistered']); }
    public function setState($id, $enabled = null, $visible = null) { $arguments = array('commandId' => $id); if ($enabled !== null) $arguments['enabled'] = (bool)$enabled; if ($visible !== null) $arguments['visible'] = (bool)$visible; $r = $this->client->call('salamander.commands.setState', $arguments); return !empty($r['updated']); }
}
class SalamatrixStorage {
    private $client; public function __construct($client) { $this->client = $client; }
    public function get($key, $default = null) { $r = $this->client->call('salamander.storage.get', array('key' => $key)); return isset($r['type']) && in_array($r['type'], array('string', 'integer', 'boolean'), true) ? $r['value'] : $default; }
    public function set($key, $value) { $this->client->call('salamander.storage.set', array('key' => $key, 'value' => $value)); }
    public function remove($key) { $r = $this->client->call('salamander.storage.remove', array('key' => $key)); return !empty($r['removed']); }
    public function clear() { $r = $this->client->call('salamander.storage.clear', array()); return !empty($r['ok']); }
    public function schema() { $r = $this->client->call('salamander.storage.schema', array()); return isset($r['settings']) ? $r['settings'] : array(); }
    public function keys() { $r = $this->client->call('salamander.storage.keys', array()); return isset($r['keys']) && is_array($r['keys']) ? $r['keys'] : array(); }
}
class SalamatrixFileOperations {
    private $client; public function __construct($client) { $this->client = $client; }
    private function run($operation) { $r = $this->client->call('salamander.fileOperations.' . $operation, array()); return isset($r['result']) ? $r['result'] : 'error'; }
    public function rename() { return $this->run('rename'); }
    public function copy() { return $this->run('copy'); }
    public function move() { return $this->run('move'); }
    public function delete() { return $this->run('delete'); }
    public function createDirectory() { return $this->run('createDirectory'); }
    public function refresh() { return $this->run('refresh'); }
    public function properties() { return $this->run('properties'); }
    private function paths($paths) { return is_array($paths) ? array_values(array_map('strval', $paths)) : array((string)$paths); }
    public function copyPaths($paths, $destination) { return $this->client->call('salamander.fileOperations.copyPaths', array('paths' => $this->paths($paths), 'destination' => (string)$destination)); }
    public function movePaths($paths, $destination) { return $this->client->call('salamander.fileOperations.movePaths', array('paths' => $this->paths($paths), 'destination' => (string)$destination)); }
    public function deletePaths($paths, $permanent = false, $panelDelete = false, $invertRecycleBin = false) { $arguments = array('paths' => $this->paths($paths), 'permanent' => (bool)$permanent); if ($panelDelete) { $arguments['panelDelete'] = true; $arguments['invertRecycleBin'] = (bool)$invertRecycleBin; } return $this->client->call('salamander.fileOperations.deletePaths', $arguments); }
    public function renamePath($path, $newName = null) { $arguments = array('path' => (string)$path); if ($newName !== null) $arguments['newName'] = (string)$newName; return $this->client->call('salamander.fileOperations.renamePath', $arguments); }
    public function createDirectoryPath($path) { return $this->client->call('salamander.fileOperations.createDirectoryPath', array('path' => (string)$path)); }
}
class SalamatrixFiles {
    private $client; public function __construct($client) { $this->client = $client; }
    private function roots($roots) { return is_array($roots) ? array_values(array_map('strval', $roots)) : array((string)$roots); }
    public function locks($path) { return $this->client->call('salamander.files.locks', array('path' => (string)$path)); }
    public function beginElevatedRead($roots) { return $this->client->call('salamander.files.beginElevatedRead', array('roots' => $this->roots($roots))); }
    public function endElevatedRead() { return $this->client->call('salamander.files.endElevatedRead', array()); }
    public function list($path, $offset = 0, $limit = 100) { return $this->client->call('salamander.files.list', array('path' => (string)$path, 'offset' => (int)$offset, 'limit' => (int)$limit)); }
    public function hash($path) { return $this->client->call('salamander.files.hash', array('path' => (string)$path)); }
}
class SalamatrixChecksum {
    private $client; public function __construct($client) { $this->client = $client; }
    public function algorithms() { return $this->client->call('salamander.checksum.algorithms', array()); }
    public function hashFile($path, $algorithms = array('SHA256'), $options = array()) {
        if (!is_array($algorithms)) $algorithms = array((string)$algorithms);
        $arguments = array('path' => (string)$path, 'algorithms' => array_values(array_map('strval', $algorithms)));
        if (is_array($options)) foreach (array('operation', 'status', 'target', 'totalDone', 'totalSize', 'cancelPath', 'cancelStorageKey') as $key)
            if (array_key_exists($key, $options)) $arguments[$key] = $options[$key];
        return $this->client->call('salamander.checksum.hashFile', $arguments);
    }
    public function createHasher($algorithms = array('SHA256')) {
        if (!is_array($algorithms)) $algorithms = array((string)$algorithms);
        $response = $this->client->call('salamander.checksum.createHasher', array('algorithms' => array_values(array_map('strval', $algorithms))));
        return (string)$response['hasherId'];
    }
    public function hashFileWithSession($hasherId, $path, $options = array()) {
        $arguments = array('hasherId' => (string)$hasherId, 'path' => (string)$path);
        if (is_array($options)) foreach (array('operation', 'status', 'target', 'totalDone', 'totalSize', 'cancelPath', 'cancelStorageKey') as $key)
            if (array_key_exists($key, $options)) $arguments[$key] = $options[$key];
        return $this->client->call('salamander.checksum.hashFileWithSession', $arguments);
    }
    public function destroyHasher($hasherId) {
        $this->client->call('salamander.checksum.destroyHasher', array('hasherId' => (string)$hasherId));
    }
}
class SalamatrixIcons {
    private $client; public function __construct($client) { $this->client = $client; }
    public function lookup($paths, $size = 16, $fallback = true) {
        $arguments = array('size' => (int)$size, 'fallback' => (bool)$fallback);
        if (is_array($paths)) $arguments['paths'] = array_values(array_map('strval', $paths));
        else $arguments['path'] = (string)$paths;
        return $this->client->call('salamander.icons.lookup', $arguments);
    }
}
class SalamatrixSides {
    private $client; public function __construct($client) { $this->client = $client; }
    public function activeTab($side = 'source') { return $this->client->call('salamander.sides.activeTab', array('side' => $side)); }
    public function context($side = 'source') { return $this->client->call('salamander.sides.context', array('side' => $side)); }
    public function tabs($side = 'source') { $r = $this->client->call('salamander.sides.tabs', array('side' => $side)); return isset($r['tabs']) ? $r['tabs'] : array(); }
    public function activateTab($tabId, $focus = true) { $r = $this->client->call('salamander.sides.activateTab', array('tabId' => (string)$tabId, 'focus' => (bool)$focus)); return !empty($r['activated']); }
    public function changePath($path, $side = 'source') { return $this->client->call('salamander.sides.changePath', array('side' => $side, 'path' => $path)); }
    public function refresh($side = 'source', $force = false, $focusFirstNewItem = false) { $r = $this->client->call('salamander.sides.refresh', array('side' => $side, 'force' => (bool)$force, 'focusFirstNewItem' => (bool)$focusFirstNewItem)); return !empty($r['ok']); }
    public function selectItem($index, $select = true, $side = 'source', $repaint = true) { $r = $this->client->call('salamander.sides.selectItem', array('side' => $side, 'index' => (int)$index, 'select' => (bool)$select, 'repaint' => (bool)$repaint)); return !empty($r['changed']); }
    public function selectAll($select = true, $side = 'source', $repaint = true) { $r = $this->client->call('salamander.sides.selectAll', array('side' => $side, 'select' => (bool)$select, 'repaint' => (bool)$repaint)); return !empty($r['changed']); }
    public function focusItem($index, $side = 'source', $partVisible = true) { $r = $this->client->call('salamander.sides.focusItem', array('side' => $side, 'index' => (int)$index, 'partVisible' => (bool)$partVisible)); return !empty($r['changed']); }
    public function createTab($side = 'source', $path = null, $index = null) { $a = array('side' => $side, 'path' => $path); if ($index !== null) $a['index'] = (int)$index; return $this->client->call('salamander.sides.createTab', $a); }
    public function closeTab($tabId) { $r = $this->client->call('salamander.sides.closeTab', array('tabId' => (string)$tabId)); return !empty($r['ok']); }
    public function reorderTab($tabId, $index) { $r = $this->client->call('salamander.sides.reorderTab', array('tabId' => (string)$tabId, 'index' => (int)$index)); return !empty($r['ok']); }
    public function moveTab($tabId, $side = 'source', $index = null) { $a = array('tabId' => (string)$tabId, 'side' => $side); if ($index !== null) $a['index'] = (int)$index; $r = $this->client->call('salamander.sides.moveTab', $a); return !empty($r['ok']); }
    public function setDetached($detached) { $r = $this->client->call('salamander.sides.setDetached', array('detached' => (bool)$detached)); return !empty($r['ok']); }
}
class SalamatrixSideView {
    private $sides; private $name;
    public function __construct($sides, $name) { $this->sides = $sides; $this->name = $name; }
    public function activeTab() { return $this->sides->activeTab($this->name); }
    public function context() { return $this->sides->context($this->name); }
    public function tabs() { return $this->sides->tabs($this->name); }
    public function activateTab($tabId, $focus = true) { return $this->sides->activateTab($tabId, $focus); }
    public function changePath($path) { return $this->sides->changePath($path, $this->name); }
    public function refresh($force = false, $focusFirstNewItem = false) { return $this->sides->refresh($this->name, $force, $focusFirstNewItem); }
    public function selectItem($index, $select = true, $repaint = true) { return $this->sides->selectItem($index, $select, $this->name, $repaint); }
    public function selectAll($select = true, $repaint = true) { return $this->sides->selectAll($select, $this->name, $repaint); }
    public function focusItem($index, $partVisible = true) { return $this->sides->focusItem($index, $this->name, $partVisible); }
    public function createTab($path = null, $index = null) { return $this->sides->createTab($this->name, $path, $index); }
    public function closeTab($tabId) { return $this->sides->closeTab($tabId); }
    public function reorderTab($tabId, $index) { return $this->sides->reorderTab($tabId, $index); }
    public function moveTab($tabId, $side = null, $index = null) { return $this->sides->moveTab($tabId, $side === null ? $this->name : $side, $index); }
    public function setDetached($detached) { return $this->sides->setDetached($detached); }
}
class SalamatrixUi {
    private $client; private $invocation; public function __construct($client, $invocation = array()) { $this->client = $client; $this->invocation = $invocation; }
    public function messageBox($message, $title = 'Salamander', $buttons = 'OK', $icon = 'Information') { $r = $this->client->call('salamander.ui.messageBox', array('message' => $message, 'title' => $title, 'buttons' => $buttons, 'icon' => $icon)); return isset($r['result']) ? $r['result'] : 0; }
    public function notify($message, $title = 'Salamander', $timeoutMs = 5000) { $r = $this->client->call('salamander.ui.notify', array('message' => $message, 'title' => $title, 'timeoutMs' => max(0, (int)$timeoutMs))); return !empty($r['shown']); }
    public function controls() { $r = $this->client->call('salamander.ui.controls', array()); return !empty($r['shown']); }
    public function fileProperties($path) { return $this->client->call('salamander.ui.fileProperties', array('path' => (string)$path)); }
    public function viewer($path, $renderer = 'auto') {
        $options = is_array($renderer) ? $renderer : array('renderer' => $renderer);
        $value = isset($options['renderer']) ? $options['renderer'] : null;
        $payload = array('path' => (string)$path, 'renderer' => is_string($value) && $value !== '' ? $value : 'auto');
        foreach (array('title', 'documentName') as $key) {
            if (isset($options[$key]) && is_string($options[$key]) && $options[$key] !== '') $payload[$key] = $options[$key];
        }
        if (isset($this->invocation['searchPhrase']) && is_string($this->invocation['searchPhrase']) && $this->invocation['searchPhrase'] !== '') {
            $payload['searchPhrase'] = $this->invocation['searchPhrase'];
            if (isset($this->invocation['searchFlags']) && is_int($this->invocation['searchFlags']) && $this->invocation['searchFlags'] >= 0) $payload['searchFlags'] = $this->invocation['searchFlags'];
        }
        $window = (isset($options['window']) && is_array($options['window'])) ? $options['window'] : $options;
        foreach (array('left', 'top', 'width', 'height', 'showCmd') as $key) {
            $value = isset($window[$key]) ? $window[$key] : null;
            if ((is_int($value) || is_float($value)) && $value >= -2147483648 && $value <= 2147483647 && floor($value) == $value) $payload[$key] = (int)$value;
        }
        if (isset($window['alwaysOnTop']) && is_bool($window['alwaysOnTop'])) $payload['alwaysOnTop'] = $window['alwaysOnTop'];
        $r = $this->client->call('salamander.ui.viewer.open', $payload);
        return isset($r['opened']) && $r['opened'] === true;
    }
    public function uptime() { $r = $this->client->call('salamander.host.uptime', array()); return (string)$r['milliseconds']; }
    public function inputBox($prompt, $title = 'Salamander', $initial = '') { return $this->client->call('salamander.ui.inputBox', array('prompt' => $prompt, 'title' => $title, 'initial' => $initial)); }
    public function pickFile($save = false, $title = '', $filter = '', $initial = '') { return $this->client->call('salamander.ui.pickFile', array('save' => (bool)$save, 'title' => $title, 'filter' => $filter, 'initial' => $initial)); }
    public function pickFolder($title = '', $initial = '') { return $this->client->call('salamander.ui.pickFolder', array('title' => $title, 'initial' => $initial)); }
    public function progress($title = 'Salamatrix', $total = 0, $twoProgressBars = false, $fileProgress = false, $cancelEnabled = true, $total2 = null) {
        $args = array('title' => $title, 'total' => (int)$total, 'twoProgressBars' => (bool)$twoProgressBars, 'fileProgress' => (bool)$fileProgress, 'cancelEnabled' => (bool)$cancelEnabled);
        if ($total2 !== null) $args['total2'] = (int)$total2;
        $r = $this->client->call('salamander.ui.progress.create', $args);
        return new SalamatrixProgress($this->client, (string)$r['progressId']);
    }
    public function operationProgress($title = 'Salamatrix', $showStatus = true) {
        $r = $this->client->call('salamander.ui.operationProgress.create', array(
            'title' => $title, 'showStatus' => (bool)$showStatus));
        return new SalamatrixOperationProgress($this->client, (string)$r['progressId']);
    }
    public function dialog($title = 'Salamander', $width = 320, $height = 180, $resizable = false) { $r = $this->client->call('salamander.ui.dialog.create', array('title' => $title, 'width' => (int)$width, 'height' => (int)$height, 'resizable' => (bool)$resizable)); return new SalamatrixDialog($this->client, (string)$r['dialogId']); }
}
class SalamatrixProgress {
    private $client; private $id; private $closed = false;
    public function __construct($client, $id) { $this->client = $client; $this->id = $id; }
    public function update($position, $total = null, $text = '', $delayedPaint = true, $position2 = null, $total2 = null) {
        $args = array('progressId' => $this->id, 'position' => (int)$position, 'text' => $text, 'delayedPaint' => (bool)$delayedPaint);
        if ($total !== null) $args['total'] = (int)$total;
        if ($position2 !== null) $args['position2'] = (int)$position2;
        if ($total2 !== null) $args['total2'] = (int)$total2;
        $r = $this->client->call('salamander.ui.progress.update', $args);
        return !isset($r['continued']) || !empty($r['continued']);
    }
    public function step($amount = 1, $delayedPaint = true) {
        $r = $this->client->call('salamander.ui.progress.step', array('progressId' => $this->id, 'amount' => (int)$amount, 'delayedPaint' => (bool)$delayedPaint));
        return !isset($r['continued']) || !empty($r['continued']);
    }
    public function setTotals($total, $total2) { $this->client->call('salamander.ui.progress.setTotals', array('progressId' => $this->id, 'total' => (int)$total, 'total2' => (int)$total2)); }
    public function setPositions($position, $position2, $delayedPaint = true) {
        $r = $this->client->call('salamander.ui.progress.setPositions', array('progressId' => $this->id, 'position' => (int)$position, 'position2' => (int)$position2, 'delayedPaint' => (bool)$delayedPaint));
        return !isset($r['continued']) || !empty($r['continued']);
    }
    public function setTitle($title) { $this->client->call('salamander.ui.progress.setTitle', array('progressId' => $this->id, 'title' => $title)); }
    public function setCancelEnabled($enabled) { $this->client->call('salamander.ui.progress.setCancelEnabled', array('progressId' => $this->id, 'enabled' => (bool)$enabled)); }
    public function isCancelled() { $r = $this->client->call('salamander.ui.progress.cancelled', array('progressId' => $this->id)); return !empty($r['cancelled']); }
    public function close() { if (!$this->closed) { $this->client->call('salamander.ui.progress.close', array('progressId' => $this->id)); $this->closed = true; } }
}
class SalamatrixOperationProgress {
    private $client; private $id; private $closed = false;
    public function __construct($client, $id) { $this->client = $client; $this->id = $id; }
    public function update($source = '', $fileDone = 0, $fileTotal = 0, $totalDone = 0, $totalSize = 0, $operation = '', $preposition = '', $target = '', $status = '') {
        $r = $this->client->call('salamander.ui.operationProgress.update', array(
            'progressId' => $this->id, 'source' => $source, 'fileDone' => (int)$fileDone, 'fileTotal' => (int)$fileTotal,
            'totalDone' => (int)$totalDone, 'totalSize' => (int)$totalSize, 'operation' => $operation,
            'preposition' => $preposition, 'target' => $target, 'status' => $status));
        return !isset($r['continued']) || !empty($r['continued']);
    }
    public function isPaused() { $r = $this->client->call('salamander.ui.operationProgress.paused', array('progressId' => $this->id)); return !empty($r['paused']); }
    public function isCancelled() { $r = $this->client->call('salamander.ui.operationProgress.cancelled', array('progressId' => $this->id)); return !empty($r['cancelled']); }
    public function close() { if (!$this->closed) { $this->client->call('salamander.ui.operationProgress.close', array('progressId' => $this->id)); $this->closed = true; } }
}
class SalamatrixClipboard {
    private $client; public function __construct($client) { $this->client = $client; }
    public function copyText($text, $showEcho = false) { $r = $this->client->call('salamander.clipboard.copyText', array('text' => $text, 'showEcho' => $showEcho)); return !empty($r['copied']); }
}
class SalamatrixDialog {
    private $client; private $id;
    public function __construct($client, $id) { $this->client = $client; $this->id = $id; }
    private function add($kind, $controlId, $text = '', $extra = array()) { $args = array('dialogId' => $this->id, 'kind' => $kind, 'controlId' => $controlId, 'text' => $text); foreach ($extra as $key => $value) $args[$key] = $value; $this->client->call('salamander.ui.dialog.add', $args); }
    public function addControl($kind, $id, $text = '', $readOnly = false, $checked = false, $dialogResult = 0, $layout = array(), $keepOpen = false, $multiline = false, $options = array()) {
        $extra = array('readOnly' => (bool)$readOnly, 'checked' => (bool)$checked, 'dialogResult' => (int)$dialogResult, 'keepOpen' => (bool)$keepOpen, 'multiline' => (bool)$multiline);
        foreach (array('x', 'y', 'width', 'height') as $name) if (is_array($layout) && array_key_exists($name, $layout)) $extra[$name] = (int)$layout[$name];
        if (is_array($options)) foreach ($options as $key => $value) $extra[$key] = $value;
        $this->add($kind, $id, $text, $extra);
    }
    public function setValidation($id, $required = false, $message = '') { $this->client->call('salamander.ui.dialog.validation', array('dialogId' => $this->id, 'controlId' => $id, 'required' => (bool)$required, 'message' => $message)); }
    public function onChange($handler) {
        $event = 'salamander.ui.dialog.' . $this->id . '.changed';
        $this->client->call('salamander.ui.dialog.events', array('dialogId' => $this->id, 'enabled' => true, 'event' => $event));
        if (!isset($this->client->handlers[$event])) $this->client->handlers[$event] = array();
        $this->client->handlers[$event][] = $handler;
        return $event;
    }
    public function offChange($event = '') {
        if ($event === '') $event = 'salamander.ui.dialog.' . $this->id . '.changed';
        $this->client->call('salamander.ui.dialog.events', array('dialogId' => $this->id, 'enabled' => false, 'event' => $event));
        unset($this->client->handlers[$event]);
    }
    public function addLabel($id, $text) { $this->add('label', $id, $text); }
    public function addTextBox($id, $text = '', $readOnly = false, $multiline = false) { $this->add('textbox', $id, $text, array('readOnly' => $readOnly, 'multiline' => (bool)$multiline)); }
    public function addFolderPicker($id, $path = '') { $this->add('folderpicker', $id, $path); }
    public function addFilePicker($id, $path = '', $filter = '', $save = false) { $this->add('filepicker', $id, $path, array('filter' => (string)$filter, 'save' => (bool)$save)); }
    public function addCheckBox($id, $text, $checked = false) { $this->add('checkbox', $id, $text, array('checked' => $checked)); }
    public function addRadioButton($id, $text, $checked = false) { $this->add('radio', $id, $text, array('checked' => $checked)); }
    public function addComboBox($id, $text = '') { $this->add('combobox', $id, $text); }
    public function addListView($id) { $this->add('listview', $id); }
    public function addTreeView($id) { $this->add('treeview', $id); }
    public function addTabControl($id) { $this->add('tabcontrol', $id); }
    public function addItem($controlId, $text, $parentIndex = -1) { $r = $this->client->call('salamander.ui.dialog.item', array('dialogId' => $this->id, 'controlId' => $controlId, 'text' => $text, 'parentIndex' => $parentIndex)); return isset($r['itemCount']) ? $r['itemCount'] : 0; }
    public function addColumn($controlId, $title, $width = 180) { $this->client->call('salamander.ui.dialog.column', array('dialogId' => $this->id, 'controlId' => $controlId, 'title' => $title, 'width' => (int)$width)); }
    public function setSelectedIndex($controlId, $index = -1) { $r = $this->client->call('salamander.ui.dialog.selection', array('dialogId' => $this->id, 'controlId' => $controlId, 'index' => (int)$index)); return isset($r['selectedIndex']) ? $r['selectedIndex'] : -1; }
    public function clearItems($controlId) { $this->client->call('salamander.ui.dialog.clearItems', array('dialogId' => $this->id, 'controlId' => $controlId)); }
    public function addButton($id, $text, $dialogResult = 1, $keepOpen = false) { $this->add('button', $id, $text, array('dialogResult' => $dialogResult, 'keepOpen' => (bool)$keepOpen)); }
    public function show() { $r = $this->client->call('salamander.ui.dialog.show', array('dialogId' => $this->id)); return isset($r['result']) ? $r['result'] : 0; }
    public function get($id) { return $this->client->call('salamander.ui.dialog.get', array('dialogId' => $this->id, 'controlId' => $id)); }
    public function set($id, $value) { $this->client->call('salamander.ui.dialog.set', array('dialogId' => $this->id, 'controlId' => $id, 'value' => $value)); }
    public function close() { $this->client->call('salamander.ui.dialog.destroy', array('dialogId' => $this->id)); }
}
class SalamatrixAi {
    private $client; public function __construct($client) { $this->client = $client; }
    public function api($topic = null) {
        $arguments = array();
        if ($topic !== null && $topic !== '') $arguments['topic'] = $topic;
        return $this->client->call('salamander.ai.api', $arguments);
    }
    public function apiDescription($topic = null) { return $this->api($topic); }
    public function generate($prompt, $context = null, $provider = null, $runtime = null, $existingScript = null, $feedback = null) {
        $arguments = array('prompt' => $prompt);
        if ($context !== null) $arguments['context'] = $context;
        if ($provider !== null) $arguments['provider'] = $provider;
        if ($runtime !== null) $arguments['runtime'] = $runtime;
        if ($existingScript !== null) $arguments['existingScript'] = $existingScript;
        if ($feedback !== null) $arguments['feedback'] = $feedback;
        return $this->client->call('salamander.ai.generate', $arguments);
    }
    public function preview($prompt, $context = null, $provider = null, $runtime = null, $existingScript = null, $feedback = null) {
        $arguments = array('prompt' => $prompt);
        if ($context !== null) $arguments['context'] = $context;
        if ($provider !== null) $arguments['provider'] = $provider;
        if ($runtime !== null) $arguments['runtime'] = $runtime;
        if ($existingScript !== null) $arguments['existingScript'] = $existingScript;
        if ($feedback !== null) $arguments['feedback'] = $feedback;
        return $this->client->call('salamander.ai.preview', $arguments);
    }
}
class SalamatrixEvents {
    private $client; public function __construct($client) { $this->client = $client; }
    public function subscribe($event, $handler) {
        $r = $this->client->call('salamander.events.subscribe', array('event' => $event));
        $id = (string)$r['subscriptionId'];
        if (!isset($this->client->handlers[$event])) $this->client->handlers[$event] = array();
        $this->client->handlers[$event][] = $handler;
        $this->client->subscriptions[$id] = $event;
        return $id;
    }
    public function unsubscribe($id) { $this->client->call('salamander.events.unsubscribe', array('subscriptionId' => (string)$id)); unset($this->client->subscriptions[(string)$id]); }
}

$entry = null;
$commandId = '';
$commandHandler = '';
$invocationJson = '{}';
$oneShot = false;
for ($i = 1; $i < count($argv); ++$i) {
    if ($argv[$i] === '--entry' && isset($argv[$i + 1])) $entry = $argv[++$i];
    elseif ($argv[$i] === '--command-id' && isset($argv[$i + 1])) $commandId = $argv[++$i];
    elseif ($argv[$i] === '--command-handler' && isset($argv[$i + 1])) $commandHandler = $argv[++$i];
    elseif ($argv[$i] === '--invocation-json' && isset($argv[$i + 1])) $invocationJson = $argv[++$i];
    elseif ($argv[$i] === '--one-shot') $oneShot = true;
}
class SalamatrixRuntimes {
    private $client; public function __construct($client) { $this->client = $client; }
    public function list() { $r = $this->client->call('salamander.runtimes.list', array()); return isset($r['runtimes']) ? $r['runtimes'] : array(); }
}
class SalamatrixFileSystem {
    private $client; public function __construct($client) { $this->client = $client; }
    public function add_item($id, $name, $options = array()) {
        $arguments = array_merge(array('id' => (string)$id, 'name' => (string)$name), $options);
        $result = $this->client->call('salamander.fileSystem.addItem', $arguments);
        return isset($result['added']) && $result['added'];
    }
    public function add_items($items) {
        $result = $this->client->call('salamander.fileSystem.addItems', array('items' => array_values($items)));
        return isset($result['addedCount']) ? (int)$result['addedCount'] : 0;
    }
    public function update_item($id, $name, $options = array()) {
        $arguments = array_merge(array('id' => (string)$id, 'name' => (string)$name), $options);
        $result = $this->client->call('salamander.fileSystem.updateItem', $arguments);
        return !empty($result['updated']) || !empty($result['added']);
    }
    public function update_items($items) {
        $result = $this->client->call('salamander.fileSystem.updateItems', array('items' => array_values($items)));
        $updated = isset($result['updatedCount']) ? (int)$result['updatedCount'] : 0;
        $added = isset($result['addedCount']) ? (int)$result['addedCount'] : 0;
        return $updated + $added;
    }
    public function remove_item($id) {
        $result = $this->client->call('salamander.fileSystem.removeItem', array('id' => (string)$id));
        return !empty($result['removed']);
    }
    public function remove_items($ids) {
        $result = $this->client->call('salamander.fileSystem.removeItems', array('ids' => array_values($ids)));
        return isset($result['removedCount']) ? (int)$result['removedCount'] : 0;
    }
}
class SalamatrixApplication {
    private $client; public function __construct($client) { $this->client = $client; }
    public function language() { return $this->client->call('salamander.host.language', array()); }
    public function appearance() { return $this->client->call('salamander.host.appearance', array()); }
}
if ($entry === null) throw new RuntimeException('Missing --entry');
$client = new SalamatrixClient();
smx_send('hello', 0, array('protocol' => 1, 'runtime' => 'php'));
do { $hello = smx_read(); } while ($hello['kind'] !== 'result' || $hello['id'] !== 0);
if (isset($hello['payload']['ok']) && !$hello['payload']['ok']) throw new RuntimeException('Salamander host rejected the worker');

$Salamander = new stdClass();
$Salamander->command_id = $commandId;
$Salamander->command_handler = $commandHandler;
$Salamander->invocation = json_decode($invocationJson, true, 32, JSON_THROW_ON_ERROR);
if (!is_array($Salamander->invocation)) throw new RuntimeException('--invocation-json must contain a JSON object');
$Salamander->commands = new SalamatrixCommands($client);
$Salamander->storage = new SalamatrixStorage($client);
$Salamander->file_operations = new SalamatrixFileOperations($client);
$Salamander->files = new SalamatrixFiles($client);
$Salamander->checksum = new SalamatrixChecksum($client);
$Salamander->icons = new SalamatrixIcons($client);
$Salamander->file_system = new SalamatrixFileSystem($client);
$Salamander->sides = new SalamatrixSides($client);
$Salamander->left_side = new SalamatrixSideView($Salamander->sides, 'left');
$Salamander->right_side = new SalamatrixSideView($Salamander->sides, 'right');
$Salamander->source_side = new SalamatrixSideView($Salamander->sides, 'source');
$Salamander->target_side = new SalamatrixSideView($Salamander->sides, 'target');
$Salamander->ui = new SalamatrixUi($client, $Salamander->invocation);
$Salamander->clipboard = new SalamatrixClipboard($client);
$Salamander->ai = new SalamatrixAi($client);
$Salamander->events = new SalamatrixEvents($client);
$Salamander->runtimes = new SalamatrixRuntimes($client);
$Salamander->application = new SalamatrixApplication($client);
include $entry;

if ($oneShot) exit(0);

while (true) {
    $frame = smx_read();
    if ($frame['kind'] === 'event') { $client->dispatchEvent($frame['payload']); continue; }
    if ($frame['kind'] === 'shutdown') break;
}
