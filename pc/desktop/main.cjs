const { app, BrowserWindow, Menu, net, protocol } = require('electron');
const { resolve } = require('node:path');
const { pathToFileURL } = require('node:url');

const title = 'Tube Jumpers: Expanded';
const gameUrl = 'tj://game/index.html';
protocol.registerSchemesAsPrivileged([
  { scheme: 'tj', privileges: { standard: true, secure: true, supportFetchAPI: true } }
]);
app.setName(title);
const profile = app.commandLine.getSwitchValue('user-data-dir');
app.setPath('userData', profile || resolve(app.getPath('appData'), 'TubeJumpersExpanded'));

async function start() {
  Menu.setApplicationMenu(null);
  protocol.handle('tj', request => {
    const url = new URL(request.url);
    if (url.host !== 'game' || url.pathname !== '/index.html') {
      return new Response(null, { status: 404 });
    }
    return net.fetch(pathToFileURL(resolve(__dirname, 'game', 'index.html')).href);
  });
  const window = new BrowserWindow({
    title, icon: resolve(__dirname, 'logo.png'), width: 1280, height: 720,
    autoHideMenuBar: true,
    webPreferences: { contextIsolation: true, sandbox: true, nodeIntegration: false, devTools: false }
  });
  window.removeMenu();
  window.webContents.setWindowOpenHandler(() => ({ action: 'deny' }));
  window.webContents.on('will-navigate', event => event.preventDefault());
  await window.loadURL(gameUrl);
}
app.whenReady().then(start).catch(error => { console.error(error); app.exit(1); });
app.on('window-all-closed', () => app.quit());
