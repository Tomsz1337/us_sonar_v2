import socket
import struct

from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QPushButton, QTextEdit
from PyQt5.QtCore import QTimer


# =====================================
# CONFIG
# =====================================

PICO_IP = "192.168.4.1"
PORT = 5005

HEADER_FORMAT = "<BBHH"   # uint8, uint8, uint16, uint16
HEADER_SIZE = struct.calcsize(HEADER_FORMAT)

# packet types
PKT_CMD = 1
PKT_ACK = 2
PKT_SENSOR = 3
PKT_SONAR = 4

# command ids
CMD_RDY = 1
CMD_SENSOR = 2
CMD_US = 3
CMD_STOP = 4

seq_counter = 0


# =====================================
# UDP
# =====================================

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("0.0.0.0", PORT))
sock.setblocking(False)


# =====================================
# GUI
# =====================================

app = QApplication([])

win = QWidget()
layout = QVBoxLayout()

log = QTextEdit()
log.setReadOnly(True)


# =====================================
# SEND
# =====================================

def send_command(cmd_id, payload=b""):
    global seq_counter

    header = struct.pack(
        HEADER_FORMAT,
        PKT_CMD,
        cmd_id,
        seq_counter,
        len(payload)
    )

    packet = header + payload
    sock.sendto(packet, (PICO_IP, PORT))

    log.append(
        f"TX -> type={PKT_CMD} id={cmd_id} seq={seq_counter} len={len(payload)}"
    )

    seq_counter += 1


# =====================================
# BUTTONS
# =====================================

btn_rdy = QPushButton("RDY")
btn_rdy.clicked.connect(lambda: send_command(CMD_RDY))

btn_sensor = QPushButton("SENSOR")
btn_sensor.clicked.connect(lambda: send_command(CMD_SENSOR))

btn_us = QPushButton("US")
btn_us.clicked.connect(lambda: send_command(CMD_US))

btn_stop = QPushButton("STOP")
btn_stop.clicked.connect(lambda: send_command(CMD_STOP))

layout.addWidget(btn_rdy)
layout.addWidget(btn_sensor)
layout.addWidget(btn_us)
layout.addWidget(btn_stop)
layout.addWidget(log)

win.setLayout(layout)
win.resize(700, 500)
win.show()


# =====================================
# PAYLOAD PARSERS
# =====================================

def parse_uint16_array(payload):
    if len(payload) % 2 != 0:
        log.append("RX ERROR: payload not aligned to uint16")
        return []

    count = len(payload) // 2

    fmt = f"<{count}H"
    values = struct.unpack(fmt, payload)

    return list(values)


# =====================================
# RX PARSER
# =====================================

def parse_packet(data):
    if len(data) < HEADER_SIZE:
        log.append("RX ERROR: packet too short")
        return

    pkt_type, pkt_id, seq, payload_len = struct.unpack(
        HEADER_FORMAT,
        data[:HEADER_SIZE]
    )

    payload = data[HEADER_SIZE:]

    if len(payload) != payload_len:
        log.append(
            f"RX ERROR: payload mismatch expected={payload_len} got={len(payload)}"
        )
        return

    log.append(
        f"\nRX <- type={pkt_type} id={pkt_id} seq={seq} len={payload_len}"
    )

    # -------------------------
    # ACK
    # -------------------------
    if pkt_type == PKT_ACK:
        log.append(f"ACK for command id = {pkt_id}")

    # -------------------------
    # SENSOR
    # -------------------------
    elif pkt_type == PKT_SENSOR:
        values = parse_uint16_array(payload)

        log.append(f"SENSOR values ({len(values)}):")
        log.append(str(values))

    # -------------------------
    # SONAR
    # -------------------------
    elif pkt_type == PKT_SONAR:
        values = parse_uint16_array(payload)

        log.append(f"SONAR samples ({len(values)}):")

        # nie spamuj 1000 próbek do GUI
        preview = values[:50]
        log.append(f"first 50: {preview}")

    else:
        log.append("Unknown packet type")


def poll_udp():
    try:
        while True:
            data, _ = sock.recvfrom(4096)
            parse_packet(data)

    except BlockingIOError:
        pass


# =====================================
# TIMER
# =====================================

timer = QTimer()
timer.timeout.connect(poll_udp)
timer.start(50)

app.exec_()