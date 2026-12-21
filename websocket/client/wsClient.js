import { readFile } from 'node:fs/promises';
import WebSocket from 'ws';

const RECONNECT_DELAY_MS = 1000;

export class WsClient {
  #socket = null;
  #closed = false;
  #handlers = new Map(); // status -> list of handlers

  // Rejects if the first connection fails. Once connected, drops are retried.
  connect(url) {
    this.#closed = false;
    return this.#open(url);
  }

  // Throws if there is no connection right now.
  send(obj) {
    if (this.#socket?.readyState !== WebSocket.OPEN) throw new Error('Not connected');
    this.#socket.send(JSON.stringify(obj));
  }

  sendJson(text, source = 'Input') {
    // Preserve integer syntax. Reserializing 2.0 would silently send 2.
    try {
      JSON.parse(text);
    } catch (error) {
      throw new Error(`${source} is not valid JSON: ${error.message}`);
    }
    if (this.#socket?.readyState !== WebSocket.OPEN) throw new Error('Not connected');
    this.#socket.send(text);
  }

  async sendFile(path) {
    this.sendJson(await readFile(path, 'utf8'), path);
  }

  // Use the status '*' to receive every message.
  on(status, handler) {
    this.#handlers.set(status, [...(this.#handlers.get(status) ?? []), handler]);
  }

  close() {
    this.#closed = true;
    this.#socket?.close();
  }

  #open(url) {
    return new Promise((resolve, reject) => {
      const socket = new WebSocket(url);
      this.#socket = socket;
      socket.on('message', (data) => this.#dispatch(data));
      socket.on('error', reject); // does nothing once the promise has resolved
      socket.on('open', () => {
        socket.on('close', () => this.#reconnect(url));
        resolve();
      });
    });
  }

  #reconnect(url) {
    if (this.#closed) return;
    setTimeout(() => {
      if (this.#closed) return;
      this.#open(url).catch(() => this.#reconnect(url));
    }, RECONNECT_DELAY_MS);
  }

  #dispatch(data) {
    let message;
    try {
      message = JSON.parse(data);
    } catch {
      console.error('Ignoring invalid JSON from server:', String(data));
      return;
    }
    for (const key of [message?.status, '*']) {
      for (const handler of this.#handlers.get(key) ?? []) handler(message);
    }
  }
}
