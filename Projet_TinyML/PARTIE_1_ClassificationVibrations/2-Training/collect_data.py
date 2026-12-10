import serial
import csv
import os
import time
import threading

PORT = "COM6"
BAUDRATE = 115200

# Dossier dataset demandé dans le projet
DATASET_DIR = "dataset_nouvelle_acquisition"
SESSION_ID = "session_01"
os.makedirs(DATASET_DIR, exist_ok=True)

CLASSES = [
    "stationary",
    "phone",
    "coffee_machine",
    "shaver"
]

files = {}
writers = {}
counts = {label: 0 for label in CLASSES}

# Préparation des fichiers CSV
for label in CLASSES:
    path = os.path.join(DATASET_DIR, f"{label}_{SESSION_ID}.csv")
    exists = os.path.exists(path) and os.path.getsize(path) > 0

    f = open(path, "a", newline="", encoding="utf-8")
    writer = csv.writer(f)

    if not exists:
        writer.writerow([
            "timestamp_ms", "label",
            "ax", "ay", "az",
            "gx", "gy", "gz"
        ])
        f.flush()

    files[label] = f
    writers[label] = writer

stop_event = threading.Event()


def receive_data(arduino):
    while not stop_event.is_set():
        line = arduino.readline().decode(
            "utf-8", errors="ignore"
        ).strip()

        if not line:
            continue

        parts = line.split(",")

        # Une mesure contient exactement 8 colonnes
        if len(parts) != 8:
            print("[ARDUINO]", line)
            continue

        label = parts[1]

        if label not in writers:
            continue

        try:
            row = [
                int(parts[0]), label,
                float(parts[2]),
                float(parts[3]),
                float(parts[4]),
                float(parts[5]),
                float(parts[6]),
                float(parts[7])
            ]

            writers[label].writerow(row)
            files[label].flush()
            counts[label] += 1

            if counts[label] % 100 == 0:
                print(
                    f"[SAUVEGARDE] {label} : "
                    f"{counts[label]} mesures"
                )

        except ValueError:
            print("[LIGNE IGNORÉE]", line)


arduino = None

try:
    print("=== TINYML : COLLECTE DES VIBRATIONS ===")
    print("Connexion à Arduino sur", PORT)

    arduino = serial.Serial(PORT, BAUDRATE, timeout=1)
    time.sleep(2)

    thread = threading.Thread(
        target=receive_data,
        args=(arduino,),
        daemon=True
    )
    thread.start()

    print("\nArduino connecté.")
    print("\nCHOIX DE LA CLASSE :")
    print("1 - stationary")
    print("2 - phone")
    print("3 - coffee_machine")
    print("4 - shaver")
    print("\nCOMMANDES :")
    print("s - commencer la collecte")
    print("x - arrêter la collecte")
    print("q - quitter")

    while True:
        command = input("\nVotre commande : ").strip().lower()

        if command in ["1", "2", "3", "4", "s", "x"]:
            arduino.write(command.encode("utf-8"))
            time.sleep(0.1)

        elif command == "q":
            break

        else:
            print("Commande invalide.")

except serial.SerialException as error:
    print("Erreur série :", error)
    print("Vérifiez COM6 et fermez le Serial Monitor Arduino.")

finally:
    stop_event.set()

    if arduino is not None and arduino.is_open:
        arduino.close()

    for f in files.values():
        f.flush()
        f.close()

    print("\nBilan des mesures enregistrées :")
    for label in CLASSES:
        print(label, ":", counts[label])

    print("Fichiers CSV enregistrés dans :", DATASET_DIR)
