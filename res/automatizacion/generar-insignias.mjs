import { readFile, writeFile } from 'node:fs/promises';
import { fileURLToPath } from 'node:url';
import path from 'node:path';

// Calcula la raíz del repositorio desde la ubicación de este generador.
const raiz = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const rutaConfiguracion = path.join(path.dirname(fileURLToPath(import.meta.url)), 'configuracion-insignias.json');
const configuracion = JSON.parse(await readFile(rutaConfiguracion, 'utf8'));

const documentos = [
  { codigo: 'es', archivo: 'README.md' },
  { codigo: 'en', archivo: 'README.en.md' },
  { codigo: 'jp', archivo: 'README.jp.md' },
  { codigo: 'zh', archivo: 'README.zh.md' },
];

function escaparHtml(texto) {
  return texto.replaceAll('&', '&amp;').replaceAll('"', '&quot;').replaceAll('<', '&lt;').replaceAll('>', '&gt;');
}

function crearUrlInsignia(insignia, etiqueta) {
  const url = new URL(insignia.url.replaceAll('{repositorio}', configuracion.repositorio));
  url.searchParams.set('style', 'flat');
  url.searchParams.set('label', etiqueta);
  for (const [nombre, valor] of Object.entries(insignia.parametros ?? {})) {
    url.searchParams.set(nombre, valor);
  }
  return url.toString();
}

for (const documento of documentos) {
  const rutaDocumento = path.join(raiz, documento.archivo);
  const contenido = await readFile(rutaDocumento, 'utf8');
  const salto = contenido.includes('\r\n') ? '\r\n' : '\n';
  const imagenes = configuracion.insignias.map((insignia) => {
    const etiqueta = insignia.etiquetas[documento.codigo];
    if (!etiqueta) throw new Error(`Falta la etiqueta ${documento.codigo} para ${insignia.url}`);
    const urlImagen = crearUrlInsignia(insignia, etiqueta);
    const urlDestino = insignia.destino.replaceAll('{repositorio}', configuracion.repositorio);
    const textoAlternativo = escaparHtml(etiqueta);
    return `<a href="${urlDestino}"><img src="${urlImagen}" alt="${textoAlternativo}" title="${textoAlternativo}"></a>`;
  }).join('&nbsp;');
  const bloque = `<!-- insignias:inicio · node res/automatizacion/generar-insignias.mjs -->${salto}${imagenes}${salto}<!-- insignias:fin -->`;
  const actualizado = contenido.replace(/<!--[ ]*insignias:inicio[^\n]*-->[\s\S]*?<!--[ ]*insignias:fin[ ]*-->/, bloque);

  if (actualizado === contenido && !contenido.includes('<!-- insignias:inicio')) {
    throw new Error(`Faltan los marcadores de insignias en ${documento.archivo}`);
  }
  if (actualizado !== contenido) await writeFile(rutaDocumento, actualizado, 'utf8');
}

console.log('Insignias generadas para los cuatro README.');
