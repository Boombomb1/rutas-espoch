# Diseño

Escena de uso: un estudiante camina al mediodía por el campus con el celular en una mano.
Por eso el tema claro es el principal, el contraste es alto y los controles están abajo. Hay modo
oscuro para la noche: sigue el tema del dispositivo hasta que la persona elige uno.

## Origen de las decisiones
- **ui-ux-pro-max**, perfil "Public Transit Guide": azul de transporte, acento naranja, estilo plano.
  El azul y el naranja se oscurecieron para leerse mejor al sol.
- **ui-ux-pro-max**, tipografía "Accessibility First": Atkinson Hyperlegible. Se descartó la
  letra que sugirió para títulos (Lexend Mega) por ser decorativa.
- **impeccable**, modo Operate: la herramienta no debe llamar la atención sobre sí misma.

## Logo
Un grafo de seis nodos en forma de celda de panal, con una abejita en el centro por la carrera de
Software. Un nodo va en naranja, el color del destino.

## Colores (tema claro)
Los del tema oscuro están en `css/estilos.css`, en `:root[data-tema="oscuro"]`.

| Uso | Color |
|---|---|
| Acción, origen y ruta | `#1d4ed8` |
| Destino | `#b93a07` |
| Texto | `#0f172a` |
| Texto secundario | `#475569` |
| Error | `#b01c1c` sobre `#fdecec` |
| Fondo del panel | `#ffffff` |

El origen es un círculo azul y el destino un cuadrado naranja: se distinguen sin depender del color.

## Letra
Atkinson Hyperlegible 400 y 700, servida desde el proyecto. Base de 16 px; el tiempo de la ruta, 32 px.

## Componentes
- Todo lo que se toca mide 48 px o más (los marcadores del mapa, 44 px) con 8 px de separación.
- Panel inferior en el celular; panel izquierdo de 380 px en PC y celular acostado.
- El panel se oculta con una flecha; en el celular deja a la vista el tiempo y la distancia.
- Con una ruta en pantalla el panel se achica para dejar ver el mapa.
- Íconos SVG de Lucide, trazo de 2 px. Sin emojis.
- Animación de búsqueda (cerca de 1 s) al pedir una ruta: explica cómo se calculó y se salta al tocar.
- Las demás transiciones son de 160 ms, solo para cambios de estado; se quitan con `prefers-reduced-motion`.
