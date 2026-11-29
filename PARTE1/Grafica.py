import os
import glob
import matplotlib.pyplot as plt
import matplotlib.patches as patches

carpeta_actual = os.path.dirname(os.path.abspath(__file__))

# Busca resultados_simulacion.txt en la carpeta actual o dentro de build
candidatos = [os.path.join(carpeta_actual, "resultados_simulacion.txt")] + \
             glob.glob(os.path.join(carpeta_actual, "build", "**", "resultados_simulacion.txt"), recursive=True)

archivos_existentes = [ruta for ruta in candidatos if os.path.exists(ruta)]

if not archivos_existentes:
    raise FileNotFoundError(
        "No se encontró 'resultados_simulacion.txt'. "
        "Ejecuta primero el programa en Qt Creator (botón verde Play) para generar el archivo."
    )

ruta_archivo = max(archivos_existentes, key=os.path.getmtime)
print(f"Leyendo datos desde: {ruta_archivo}\n")

trayectorias = {}
posiciones_por_tiempo = {}  # {(tiempo, id): (x, y)}
colisiones = []

# 1. Leer posiciones y colisiones del archivo
with open(ruta_archivo, "r") as f:
    for linea in f:
        if linea.startswith("#") or not linea.strip():
            continue
        partes = linea.strip().split(",")
        
        if partes[0] == "POS":
            t = round(float(partes[1]), 4)
            pid = int(partes[2])
            x = float(partes[3])
            y = float(partes[4])
            
            if pid not in trayectorias:
                trayectorias[pid] = {"x": [], "y": []}
            trayectorias[pid]["x"].append(x)
            trayectorias[pid]["y"].append(y)
            posiciones_por_tiempo[(t, pid)] = (x, y)
            
        elif partes[0] == "COL":
            t = round(float(partes[1]), 4)
            tipo = partes[2]
            detalle = partes[3]
            # Extraer el ID principal de la partícula (ej. "Particula_1..." -> 1)
            pid_principal = int(detalle.split("_")[1])
            colisiones.append((t, tipo, detalle, pid_principal))

# 2. Configurar la gráfica
fig, ax = plt.subplots(figsize=(9, 9))
ax.set_xlim(0, 100)
ax.set_ylim(0, 100)
ax.set_aspect('equal')
ax.set_title("Simulación de Colisiones Múltiples: Trayectorias y Eventos (Actividad 2.1)")
ax.set_xlabel("Posición X")
ax.set_ylabel("Posición Y")
ax.grid(True, linestyle="--", alpha=0.5)

# Dibujar los 4 obstáculos cuadrados estáticos
obstaculos = [(30, 30, 12), (70, 30, 12), (30, 70, 12), (70, 70, 12)]
for ox, oy, lado in obstaculos:
    rect = patches.Rectangle((ox - lado/2, oy - lado/2), lado, lado, 
                             linewidth=1.5, edgecolor='black', facecolor='gray', alpha=0.6)
    ax.add_patch(rect)

# Dibujar trayectorias
for pid, coords in trayectorias.items():
    ax.plot(coords["x"], coords["y"], label=f"Partícula {pid}", linewidth=1.8, zorder=2)
    ax.scatter(coords["x"][0], coords["y"][0], marker='o', s=40, zorder=3)
    ax.scatter(coords["x"][-1], coords["y"][-1], marker='x', s=50, zorder=3)

# 3. Ubicar y graficar cada tipo de colisión en su coordenada exacta
col_pared_x, col_pared_y = [], []
col_obs_x, col_obs_y = [], []
col_part_x, col_part_y = [], []

print("=== REGISTRO DE COLISIONES ===")
for t, tipo, detalle, pid in colisiones:
    print(f"t = {t:5.2f} s | {tipo:9s} | {detalle}")
    if (t, pid) in posiciones_por_tiempo:
        cx, cy = posiciones_por_tiempo[(t, pid)]
        if tipo == "PARED":
            col_pared_x.append(cx)
            col_pared_y.append(cy)
        elif tipo == "OBSTACULO":
            col_obs_x.append(cx)
            col_obs_y.append(cy)
        elif tipo == "PARTICULA":
            col_part_x.append(cx)
            col_part_y.append(cy)

if col_pared_x:
    ax.scatter(col_pared_x, col_pared_y, marker='D', color='dodgerblue', edgecolor='black', 
               s=55, label="Choque Pared (Elástico)", zorder=4)
if col_obs_x:
    ax.scatter(col_obs_x, col_obs_y, marker='^', color='crimson', edgecolor='black', 
               s=75, label="Choque Obstáculo (Inelástico)", zorder=5)
if col_part_x:
    ax.scatter(col_part_x, col_part_y, marker='*', color='gold', edgecolor='black', 
               s=180, label="Fusión Partículas (Inelástico)", zorder=6)

ax.legend(loc="upper right", fontsize=8.5)
print(f"\nTotal de colisiones graficadas: {len(colisiones)}")
plt.tight_layout()
plt.show()