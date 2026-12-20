warning: in the working copy of 'pizarra.html', LF will be replaced by CRLF the next time Git touches it
[1mdiff --git a/pizarra.html b/pizarra.html[m
[1mindex b64614e..467d46e 100644[m
[1m--- a/pizarra.html[m
[1m+++ b/pizarra.html[m
[36m@@ -125,14 +125,14 @@[m
       <tr><td><kbd>H</kbd></td><td>Ocultar / mostrar el menú</td></tr>[m
       <tr><td><kbd>Supr</kbd></td><td>Borrar selección</td></tr>[m
       <tr><td><kbd>Ctrl+Z</kbd> / <kbd>Ctrl+Y</kbd></td><td>Deshacer / Rehacer</td></tr>[m
[31m-      <tr><td><kbd>Ctrl+C</kbd> <kbd>Ctrl+V</kbd> <kbd>Ctrl+D</kbd></td><td>Copiar · Pegar (también imágenes) · Duplicar</td></tr>[m
[32m+[m[32m      <tr><td><kbd>Ctrl+C</kbd> <kbd>Ctrl+V</kbd> <kbd>Ctrl+J</kbd>/<kbd>D</kbd></td><td>Copiar · Pegar (también imágenes) · Duplicar selección</td></tr>[m
       <tr><td><kbd>Ctrl+A</kbd></td><td>Seleccionar todo</td></tr>[m
       <tr><td><kbd>Ctrl+S</kbd> / <kbd>Ctrl+O</kbd></td><td>Guardar / Abrir archivo .pizarra</td></tr>[m
       <tr><td><kbd>Ctrl+Shift+S</kbd> / <kbd>Ctrl+Shift+C</kbd></td><td>Exportar PNG / Copiar como imagen</td></tr>[m
       <tr><td>Doble clic</td><td>Editar texto (o crear uno nuevo)</td></tr>[m
       <tr><td><kbd>Esc</kbd> / <kbd>Ctrl+Enter</kbd></td><td>Terminar de escribir</td></tr>[m
     </table>[m
[31m-    <p style="color:#777;font-size:12px;margin:12px 0 0">El borrador borra por pedacitos (el grosor cambia su tamaño); con Shift apretado borra trazos enteros. Todo se guarda solo en esta compu; usá "Guardar" para tener archivos aparte.</p>[m
[32m+[m[32m    <p style="color:#777;font-size:12px;margin:12px 0 0">El borrador borra por pedacitos, también textos e imágenes (el grosor cambia su tamaño); con Shift apretado borra trazos enteros. Todo se guarda solo en esta compu; usá "Guardar" para tener archivos aparte.</p>[m
   </div>[m
 </div>[m
 [m
[36m@@ -266,7 +266,46 @@[m [mfunction getImg(it) {[m
   if (!img) { img = new Image(); img.onload = draw; img.src = it.src; imgCache.set(it.id, img); }[m
   return img;[m
 }[m
[32m+[m[32m// Text & images erased in parts: marks [x, y, r] stored relative to the item (in "unit" lengths),[m
[32m+[m[32m// so they follow it when moved or scaled. Rendered through a cached offscreen canvas.[m
[32m+[m[32mconst eraseUnit = it => it.type === 'text' ? it.fs : it.w;[m
[32m+[m[32mconst erasedCache = new Map();[m
[32m+[m[32mfunction drawErased(c, it) {[m
[32m+[m[32m  if (it.type === 'image') { const img = getImg(it); if (!(img.complete && img.naturalWidth)) return; }[m
[32m+[m[32m  const m = c.getTransform(), k0 = Math.hypot(m.a, m.b) || 1;[m
[32m+[m[32m  const pad = it.type === 'text' ? it.fs * 0.3 : 0, bw = it.w + pad * 2, bh = it.h + pad * 2;[m
[32m+[m[32m  const k = Math.min(Math.pow(2, Math.ceil(Math.log2(k0) * 2) / 2), 4096 / Math.max(bw, bh, 1));[m
[32m+[m[32m  const er = it.erase, key = [k, it.w, it.h, it.fs, it.color, it.text, er.length, er[er.length - 1].join()].join('|');[m
[32m+[m[32m  let e = erasedCache.get(it.id);[m
[32m+[m[32m  if (!e || e.key !== key) {[m
[32m+[m[32m    const cvs = (e && e.cvs) || document.createElement('canvas');[m
[32m+[m[32m    cvs.width = Math.max(1, Math.ceil(bw * k)); cvs.height = Math.max(1, Math.ceil(bh * k));[m
[32m+[m[32m    const x = cvs.getContext('2d');[m
[32m+[m[32m    x.setTransform(k, 0, 0, k, (pad - it.x) * k, (pad - it.y) * k);[m
[32m+[m[32m    drawItem(x, { ...it, erase: null });[m
[32m+[m[32m    x.globalCompositeOperation = 'destination-out';[m
[32m+[m[32m    const u = eraseUnit(it);[m
[32m+[m[32m    x.beginPath();[m
[32m+[m[32m    for (const [mx, my, mr] of er) { const cx = it.x + mx * u, cy = it.y + my * u; x.moveTo(cx + mr * u, cy); x.arc(cx, cy, mr * u, 0, Math.PI * 2); }[m
[32m+[m[32m    x.fill();[m
[32m+[m[32m    e = { key, cvs }; erasedCache.set(it.id, e);[m
[32m+[m[32m  }[m
[32m+[m[32m  c.drawImage(e.cvs, it.x - pad, it.y - pad, bw, bh);[m
[32m+[m[32m}[m
[32m+[m[32mfunction isBlank(it) { // true when the eraser removed every visible pixel[m
[32m+[m[32m  if (it.type === 'image') { const img = getImg(it); if (!(img.complete && img.naturalWidth)) return false; }[m
[32m+[m[32m  const pad = it.type === 'text' ? it.fs * 0.3 : 0, k = 200 / Math.max(it.w + pad * 2, it.h + pad * 2, 1);[m
[32m+[m[32m  const c = document.createElement('canvas');[m
[32m+[m[32m  c.width = Math.max(1, Math.ceil((it.w + pad * 2) * k)); c.height = Math.max(1, Math.ceil((it.h + pad * 2) * k));[m
[32m+[m[32m  const x = c.getContext('2d');[m
[32m+[m[32m  x.setTransform(k, 0, 0, k, (pad - it.x) * k, (pad - it.y) * k);[m
[32m+[m[32m  drawItem(x, it);[m
[32m+[m[32m  const d = x.getImageData(0, 0, c.width, c.height).data;[m
[32m+[m[32m  for (let i = 3; i < d.length; i += 4) if (d[i] > 20) return false;[m
[32m+[m[32m  return true;[m
[32m+[m[32m}[m
 function drawItem(c, it) {[m
[32m+[m[32m  if (it.erase && it.erase.length && (it.type === 'text' || it.type === 'image')) return drawErased(c, it);[m
   c.strokeStyle = c.fillStyle = it.color; c.lineWidth = it.size; c.lineCap = 'round'; c.lineJoin = 'round';[m
   switch (it.type) {[m
     case 'stroke': {[m
[36m@@ -485,7 +524,10 @@[m [mfunction endAction() {[m
       if (c.type !== 'stroke' && Math.abs(c.x2 - c.x1) < 1 && Math.abs(c.y2 - c.y1) < 1) break;[m
       snapshot(); items.push(c); break;[m
     }[m
[31m-    case 'erase': if (a.changed) pushUndo(a.before); break;[m
[32m+[m[32m    case 'erase':[m
[32m+[m[32m      if (a.touched) items = items.filter(it => !(a.touched.has(it.id) && isBlank(it)));[m
[32m+[m[32m      if (a.changed) pushUndo(a.before);[m
[32m+[m[32m      break;[m
     case 'move': if (a.moved) pushUndo(a.before); break;[m
     case 'scale': pushUndo(a.before); break;[m
     case 'marquee': {[m
[36m@@ -518,13 +560,22 @@[m [mcv.addEventListener('wheel', e => {[m
   zoomAt(e.clientX, e.clientY, Math.exp(-dy * (e.ctrlKey ? 0.01 : 0.0015)));[m
 }, { passive: false });[m
 [m
[31m-// Eraser: cuts strokes/shapes into pieces. Hold Shift to erase whole objects. Text & images go whole.[m
[32m+[m[32m// Eraser: cuts strokes/shapes into pieces and rubs out parts of text & images. Hold Shift to erase whole objects.[m
 function eraseAt(p, whole) {[m
   const r = eraserR() / view.s;[m
   let changed = false;[m
   const out = [];[m
   for (const it of items) {[m
     if (!hit(it, p.x, p.y, r)) { out.push(it); continue; }[m
[32m+[m[32m    if (!whole && (it.type === 'text' || it.type === 'image')) {[m
[32m+[m[32m      out.push(it);[m
[32m+[m[32m      const u = eraseUnit(it), r4 = v => Math.round(v * 1e4) / 1e4;[m
[32m+[m[32m      const mark = [r4((p.x - it.x) / u), r4((p.y - it.y) / u), r4(r / u)];[m
[32m+[m[32m      const er = it.erase || (it.erase = []), last = er[er.length - 1];[m
[32m+[m[32m      if (last && Math.hypot(last[0] - mark[0], last[1] - mark[1]) < mark[2] * 0.25 && Math.abs(last[2] - mark[2]) < 1e-3) continue;[m
[32m+[m[32m      er.push(mark); changed = true; (action.touched || (action.touched = new Set())).add(it.id);[m
[32m+[m[32m      continue;[m
[32m+[m[32m    }[m
     changed = true;[m
     if (whole || it.type === 'text' || it.type === 'image') continue;[m
     for (const s of toStrokes(it)) out.push(...cutStroke(s, p, r));[m
[36m@@ -610,7 +661,7 @@[m [mfunction commitText() {[m
     const it = items.find(i => i.id === e.id);[m
     if (it) {[m
       if (!txt.trim()) { snapshot(); items = items.filter(i => i !== it); }[m
[31m-      else if (txt !== it.text || e.color !== it.color) { snapshot(); it.text = txt; it.color = e.color; measure(it); }[m
[32m+[m[32m      else if (txt !== it.text || e.color !== it.color) { snapshot(); if (txt !== it.text) delete it.erase; it.text = txt; it.color = e.color; measure(it); }[m
     }[m
   } else if (txt.trim()) {[m
     snapshot();[m
[36m@@ -701,7 +752,7 @@[m [mwindow.addEventListener('keydown', e => {[m
     else if (k === 'a') { setTool('select'); selected = new Set(items.map(i => i.id)); draw(); }[m
     else if (k === 's') e.shiftKey ? exportPNG() : saveFile();[m
     else if (k === 'o') openFile();[m
[31m-    else if (k === 'd') duplicate();[m
[32m+[m[32m    else if (k === 'd' || k === 'j') duplicate();[m
     else if (k === '0') zoomAt(W / 2, H / 2, 1 / view.s);[m
     else if (k === '=' || k === '+') zoomAt(W / 2, H / 2, 1.2);[m
     else if (k === '-') zoomAt(W / 2, H / 2, 1 / 1.2);[m
