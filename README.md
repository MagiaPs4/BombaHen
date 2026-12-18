<h1 align="center">VI-Patch</h1>

<p align="center">
  <strong>Parches para Grand Theft Auto VI en PS5.</strong><br>
</p>

<p align="center">
  <code>PPSA38500</code> &nbsp;&middot;&nbsp;
  <code>v01.002.001</code> &nbsp;&middot;&nbsp;
  <code>v01.002.002</code>
</p>

<p align="center"><em>Traducción al español. Original en inglés: <a href="README.en.md">README.en.md</a></em></p>

---

VI-Patch es un conjunto de parches para Grand Theft Auto VI. Úsalos con [PS Patch System](https://github.com/illusionyy/ps-patch-system) o con el **VI-Patch Payload**.

---

## Parches

- **Unlock FPS (solo XML)**: 60 FPS a 60 Hz, o 120 FPS a 120 Hz (con 120 Hz forzado en los ajustes de PS Patch System).

- **60 FPS**: quita el límite de 30 fps. Necesita 120 Hz forzado en los ajustes de PS Patch System.

- **40 FPS**: bloquea el juego a 40 FPS estables. Necesita salida a 120 Hz (forzada en los ajustes de PS Patch System).

- **1080p**: renderiza el juego a 1080p en vez de 1440p. Funciona solo (30 FPS) o junto con 60 FPS.

- **720p**: renderiza a 720p en vez de 1440p. Úsalo junto con 60 FPS.

- **Preset PS5 Pro (TAA / PSSR)**: el juego usa el preset gráfico de la PS5 normal, para más FPS. **con TAA** da más FPS; **con PSSR** mantiene el escalador PSSR de la Pro. Usa solo uno. Hecho por [Criminal](https://github.com/TheaCriminal) y Raul.

- **Ultrawide 21:9 / 32:9**: para monitores ultrawide. El juego renderiza en 21:9 o 32:9 comprimido en la señal 16:9 (la PS5 solo emite 16:9), y tu monitor lo estira de nuevo. No es compatible con el parche de FOV en tercera persona.

- **Weather fix**: en la versión 01.002.001 el clima se queda atascado en días soleados (un fallo del juego). Esto devuelve la lluvia, las tormentas, los huracanes, la niebla y las cuatro estaciones.

- **Weather fix Classic**: el primer arreglo del clima. Vuelven la lluvia, las tormentas, la niebla y todas las estaciones, sin seguir los capítulos de la historia. Usa este **o** Weather fix, no ambos.

- **Uncensored (parche experimental)**: versión de Australia/Nueva Zelanda. Restaura los objetos eliminados y su aumento de resistencia.

- **Close game fix**: corrige el cuelgue y el error `CE-108255-1` al cerrar el juego. Hecho por [Eizovoid](https://github.com/Eizovoid/gta-vi-ps5-patches).

- **First person**: pulsa **R3** + **cruceta Derecha** para cambiar entre primera y tercera persona. El FOV se puede cambiar con el parche Unlock hidden settings.

- **Skip intro logos**: se salta la película del logo de Rockstar, así que el juego pasa directamente a cargar.

- **Mandy replaces Lucia**: Lucia se convierte en Mandy, con su propia cara, cuerpo y atuendos. Funciona en una partida nueva y en partidas guardadas: en una partida guardada, el aspecto guardado de Lucia se convierte en Mandy unos segundos después de cargar.

- **Vicky replaces Lucia**: Lucia se convierte en Vicky, con su propia cara y atuendo por defecto. Es solo un cambio de modelo, espera fallos. Funciona en una partida nueva y en partidas guardadas: en una partida guardada, el aspecto guardado de Lucia se convierte en Vicky unos segundos después de cargar.

- **Custom radio (solo payload)**: una nueva emisora **Custom** en la rueda de radio que reproduce **tu propia música**. Pon archivos **MP3, FLAC, OGG o WAV** en `/data/vi-patch/radio/` o en una carpeta llamada `radio` en una unidad USB. En un coche, abre la rueda de radio y elige **Custom** (el [icono VI](https://github.com/ZiZc3/VI-Patch/blob/main/src/icon/custom-icon-flat.png)).
  - **Carpetas:** crea carpetas dentro de `radio`, una por lista de reproducción (hasta 16). Cada una muestra su propio nombre e imagen en la rueda (pon un `cover.png` o `cover.jpg` en la carpeta).
  - **Controles:** **R2 / L2** (rueda abierta) = canción siguiente / anterior · **L3** (rueda abierta) = carpeta siguiente · **L3 + cruceta Derecha / Izquierda** = canción siguiente / anterior en cualquier momento.
> [!NOTE]
> **Custom radio** necesita Unlock hidden settings = 1 para mostrar los nombres de canciones, carpetas y portadas en la rueda de radio.

- **Unlock hidden settings (solo payload)**: muestra los ajustes que el juego oculta en el menú. **Cámara → Primera persona**: campo visual, también en vehículos, balanceo de cabeza, nivelado automático de cámara, primera persona a cubierto / en vehículos / en ragdoll, cámara del capó, bajo el agua, y **Mando → Apuntar y mirar en primera persona**: sensibilidad y aceleración de la mirada y la puntería en primera persona, además de los ajustes del ratón.

- **Third person FOV (solo payload)**: una vista en tercera persona más amplia o más cercana, configurada en `/data/vi-patch/fov.txt` y que se puede cambiar mientras juegas.

- **No clothing**: mantén la **cruceta Abajo** y pulsa **R3** para quitarte la ropa. Hazlo otra vez para ponértela. Funciona con Jason y Lucia.

- **Freecam**: pulsa **R3** + **cruceta Izquierda** para volar libremente con la cámara, y otra vez para volver. El **stick izquierdo** mueve, el **stick derecho** mira, **R1** / **L1** suben / bajan, mantén **R2** para ir más rápido o **L2** para ir más lento, **cruceta Arriba** / **Abajo** duplican o reducen a la mitad la velocidad (con el payload se guarda en `/data/vi-patch/freecam.txt`). El juego sigue en marcha y el personaje se queda donde está. Hecho por [SoftCastleCode](https://github.com/SoftCastleCode).

- **Gyro aim**: apunta moviendo el mando. Mantén **L2** en tercera persona, primera persona y al apuntar con la mira (**R3** al apuntar en primera persona). En el payload es la fila **Gyro** de la pestaña **VI-PATCH** (desactivada por defecto). La pestaña **Cámara** tiene deslizadores independientes **Gyro sensib. X** y **Gyro sensib. Y** para la sensibilidad izquierda/derecha y arriba/abajo.

- **Gore dead bodies**: ahora también puedes arrancar cabezas, brazos y piernas a los cadáveres.

- **Dismemberment**: arranca cabezas, brazos y piernas. Elige con qué frecuencia: 25 %, 50 % o 100 % (100 % = de un disparo). En el payload es el deslizador **Desmembrar** (0-100) en la pestaña **VI-PATCH** → **Gore**.

- **No Vignette**: sin esquinas oscuras al conducir rápido o apuntar.

- **No Dark Edges**: quita el oscurecimiento de la parte superior, inferior y los lados de la pantalla.

- **No Motion Blur**: quita por completo el desenfoque de movimiento. El ajuste del propio juego solo lo reduce.

- **No Bloom**: quita el resplandor alrededor de las luces, el sol y el cielo.

- **No depth of field**: desactiva el efecto de profundidad de campo.

- **No lens flare**: quita los destellos de lente del sol y las luces.

- **No Camera Shake**: quita el temblor de la cámara al disparar, en explosiones y al conducir rápido.

- **Color filter (solo payload)**: da a todo el juego un aspecto de color desde la pestaña VI-PATCH → Imagen. **Filtro color** elige el aspecto, cambia en vivo y se mantiene en el siguiente inicio; los efectos propios del juego (y las escenas que los usan) tienen prioridad mientras se ejecutan. **Necesita Unlock hidden settings**. Hecho por [SoftCastleCode](https://github.com/SoftCastleCode).

  <table>
  <tr><td align="center"><a href="images/color-filter/off.jpg"><img src="images/color-filter/off.jpg" width="260" alt="0 No (el juego)"></a><br>0 No (el juego)</td><td align="center"><a href="images/color-filter/vice-neon.jpg"><img src="images/color-filter/vice-neon.jpg" width="260" alt="1 Vice Neon"></a><br>1 Vice Neon</td><td align="center"><a href="images/color-filter/miami-pink.jpg"><img src="images/color-filter/miami-pink.jpg" width="260" alt="2 Rosa Miami"></a><br>2 Rosa Miami</td></tr>
  <tr><td align="center"><a href="images/color-filter/mexico-filter.jpg"><img src="images/color-filter/mexico-filter.jpg" width="260" alt="3 Filtro México"></a><br>3 Filtro México</td><td align="center"><a href="images/color-filter/golden-hour.jpg"><img src="images/color-filter/golden-hour.jpg" width="260" alt="4 Hora dorada"></a><br>4 Hora dorada</td><td align="center"><a href="images/color-filter/synthwave.jpg"><img src="images/color-filter/synthwave.jpg" width="260" alt="5 Synthwave"></a><br>5 Synthwave</td></tr>
  <tr><td align="center"><a href="images/color-filter/noir.jpg"><img src="images/color-filter/noir.jpg" width="260" alt="6 Noir"></a><br>6 Noir</td><td align="center"><a href="images/color-filter/old-film.jpg"><img src="images/color-filter/old-film.jpg" width="260" alt="7 Cine antiguo"></a><br>7 Cine antiguo</td><td align="center"><a href="images/color-filter/night-vision.jpg"><img src="images/color-filter/night-vision.jpg" width="260" alt="8 Visión nocturna"></a><br>8 Visión nocturna</td></tr>
  <tr><td align="center"><a href="images/color-filter/bleach.jpg"><img src="images/color-filter/bleach.jpg" width="260" alt="9 Lavado"></a><br>9 Lavado</td><td align="center"><a href="images/color-filter/cold-blue.jpg"><img src="images/color-filter/cold-blue.jpg" width="260" alt="10 Azul frío"></a><br>10 Azul frío</td><td align="center"><a href="images/color-filter/matrix.jpg"><img src="images/color-filter/matrix.jpg" width="260" alt="11 Matrix"></a><br>11 Matrix</td></tr>
  </table>

---

## ¿XML o Payload?

La mayoría de los parches funcionan con **ambos**. Algunos no:

- 📦 **Solo payload:** Custom radio · Unlock hidden settings · Third person FOV · Color filter · interruptor de 120 Hz
- 📄 **Solo XML:** Unlock FPS

> [!NOTE]
> Los parches marcados como **(solo payload)** o **(solo XML)** en la lista de arriba solo funcionan con esa opción.

---

Usa el XML o el payload, no ambos.

## Usar el XML

Necesitas una PS5 con **[PS Patch System](https://github.com/illusionyy/ps-patch-system)** en ejecución.

1. Copia `PPSA38500.xml` en `/data/user/patches/xml_prospero/`.
2. Activa los parches que quieras en PS Patch System.
3. Inicia el juego.

## Usar el Payload

1. Envía `vi-patch.elf` con tu cargador de payloads **antes** de iniciar el juego.
2. Inicia el juego.
3. 60 FPS y Weather fix están activados por defecto, y puedes activar otros parches en `/data/vi-patch/vipatch.txt`.

> [!TIP]
> **Elige tus parches** en `/data/vi-patch/vipatch.txt` (se crea en la primera ejecución). Pon un parche a `1` para activarlo o a `0` para desactivarlo, y vuelve a enviar el payload antes de iniciar el juego. **Los nombres (claves) se dejan en inglés a propósito**: el payload las lee tal cual.
>
> ```ini
> 60 FPS=1
> 40 FPS=0
> 120 Hz=1
> 1080p=0
> 720p=0
> First person=0
> No Vignette=0
> No Dark Edges=0
> No depth of field=0
> No lens flare=0
> No Motion Blur=0
> No Camera Shake=0
> No Bloom=0
> Freecam=0
> Gyro aim=0
> Custom radio=1
> Skip intro logos=0
> Weather fix=1
> Weather fix Classic=0
> No clothing=0
> Mandy replaces Lucia=0
> Vicky replaces Lucia=0
> Close game fix=0
> Gore dead bodies=0
> Uncensored=0
> PS5 preset on PS5 Pro with PSSR=0
> PS5 preset on PS5 Pro with TAA=0
> Unlock hidden settings=1
> Ultrawide 21:9=0
> Ultrawide 32:9=0
> FOV=1
> ```

### Payload Manager

Instala y actualiza el payload desde **[PS5 Payload Manager](https://github.com/itsPLK/ps5-payload-manager)**:

1. Ve a **Settings** → **Manage Sources** → **Add Source**.
2. Pega esta URL y pulsa **Add**:
   ```
   https://github.com/ZiZc3/VI-Patch/releases/latest/download/payloads.json
   ```
3. Instala **VI-Patch** desde la categoría **Get Payloads**. Las nuevas versiones aparecen como actualizaciones.

> [!IMPORTANT]
> Los parches están hechos solo para las versiones del juego **01.002.001** y **01.002.002**.

---

## Créditos

- **[PS Patch System](https://github.com/illusionyy/ps-patch-system)** de illusionyy: el cargador de parches
- **[Eizovoid](https://github.com/Eizovoid/gta-vi-ps5-patches)**: el Close game fix
- **[idarius](https://github.com/idarius)** y **[TaPiOn-](https://github.com/TaPiOn-)**: los hallazgos detrás del Weather fix
- **Criminal**: el parche de 60 FPS, Unlock FPS, el arreglo del tiempo de fotograma y los presets de PS5 Pro
- **[HSgod](https://github.com/HSgod/ps5-fpsunlocker-gta6)**: investigación sobre el límite de 30 FPS y la resolución de render, y la vía de 120 Hz
- **[OverkillLabs3](https://github.com/OverkillLabs3)**: la investigación y el parche de No Dark Edges
- **[Kemerd / Broadside-RT](https://github.com/Kemerd/Broadside-RT)**: el método de proyección usado por el parche de FOV
- **[SoftCastleCode](https://github.com/SoftCastleCode)**: la Freecam, el arreglo de no clothing y el Color filter, Mandy / Vicky en partidas guardadas
- **[Swordpdf](https://github.com/Swordpdf/ps5-mvfg)**: el tiempo de 120 Hz usado por el payload
- **[mackron / dr_libs](https://github.com/mackron/dr_libs)** y **Sean Barrett / stb_vorbis**: los decodificadores MP3, FLAC, WAV y OGG de Custom radio (dominio público)
- **[Gyro4All](https://github.com/gfgerard/Gyro4All)** de gfgerard: el método de cámara detrás de Gyro aim (MIT)
- **[lowbit](https://github.com/lowbit)**: el trabajo detrás del nombre de la canción en la rueda, el salto R2 / L2, la emisión en vivo y la nivelación de volumen de Custom radio, y Custom en estéreo
