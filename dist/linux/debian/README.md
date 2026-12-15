# Compilar paquetes .deb

Renombra el archivo fuente como `ninevisor_#.#.orig.tar.gz` y extráelo en una carpeta `ninevisor-#.#`. Copia la carpeta `debian` dentro de ella. Actualiza las versiones de `control` y `changelog`, la fecha del registro de cambios y los datos de mantenimiento que correspondan.

Para generar los paquetes binarios, compilo primero el paquete fuente y uso los binarios de Launchpad PPA.
