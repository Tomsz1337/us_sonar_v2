import socket
import threading
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QPushButton, QTextEdit

PICO_IP = "192.168.4.1"
PORT_TX = 5006      # do Pico
PORT_RX = 5005      # ACK z Pico

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("0.0.0.0", PORT_RX))
sock.settimeout(1)

# ---------- GUI ----------
app = QApplication([])

win = QWidget()
layout = QVBoxLayout()

log = QTextEdit()
log.setReadOnly(True)

def log_msg(msg):
    log.append(msg)

def send(cmd):
    sock.sendto(cmd.encode(), (PICO_IP, PORT_TX))
    log_msg(f"TX: {cmd}")

btn_rdy = QPushButton("RDY")
btn_rdy.clicked.connect(lambda: send("rdy"))

btn_sensor = QPushButton("SENSOR")
btn_sensor.clicked.connect(lambda: send("sen"))

btn_stop = QPushButton("STOP")
btn_stop.clicked.connect(lambda: send("stp"))

layout.addWidget(btn_rdy)
layout.addWidget(btn_sensor)
layout.addWidget(btn_stop)
layout.addWidget(log)

win.setLayout(layout)
win.show()

# ---------- RX thread ----------
def rx_loop():
    while True:
        try:
            data, addr = sock.recvfrom(2048)
            msg = data.decode(errors="ignore")
            log_msg(f"RX: {msg}")
        except socket.timeout:
            pass

threading.Thread(target=rx_loop, daemon=True).start()

app.exec_()