/* Deja el emulador disponible sin conexión. Solo guarda los archivos de esta página:
   ni los juegos ni las respuestas de GitHub pasan por aquí. */
const CAJA = 'atari-bolsillo-3';
const PIEZAS = ['./', 'atari800.js', 'atari800.wasm', 'manifest.webmanifest', 'iconos/icono-180.png', 'iconos/icono-192.png', 'iconos/icono-512.png', 'iconos/icono-maskable-512.png'];
self.addEventListener('install', e => e.waitUntil(caches.open(CAJA).then(c => c.addAll(PIEZAS)).then(() => self.skipWaiting())));
self.addEventListener('activate', e => e.waitUntil(caches.keys().then(l => Promise.all(l.filter(k => k.startsWith('atari-bolsillo-') && k !== CAJA).map(k => caches.delete(k)))).then(() => self.clients.claim())));
/* primero la red, para recibir las mejoras; si falla o tarda, lo guardado */
self.addEventListener('fetch', e => {
 const u = new URL(e.request.url);
 if (e.request.method !== 'GET' || u.origin !== location.origin) return;
 e.respondWith((async () => {
  const caja = await caches.open(CAJA), clave = u.origin + u.pathname;
  const red = fetch(e.request).then(r => { if (r.ok) e.waitUntil(caja.put(clave, r.clone())); return r; });
  const guardado = await caja.match(clave);
  if (!guardado) return red;
  return Promise.race([red.catch(() => guardado), new Promise(s => setTimeout(() => s(guardado), 3000))]);
 })());
});
