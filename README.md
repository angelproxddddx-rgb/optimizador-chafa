# Ultra Optimizador Extremo

Mod para Geode 5 y Geometry Dash para Windows 2.2091. Las opciones se cambian
desde la configuracion del mod en Geode.

## Compilar

Instala el Geode SDK y define `GEODE_SDK` con la ruta a esa instalacion. Luego,
desde esta carpeta:

```sh
cmake -S . -B build
cmake --build build --config Release
```

El proyecto solo declara compatibilidad con Windows, igual que la configuracion
original. Los ajustes que actuan al crear objetos pueden requerir reiniciar el
nivel despues de cambiar su valor.
