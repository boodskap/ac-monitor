"""AC monitor board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
# The far left corner stays free: the three cables come in there and are tied behind the wall
b = Board("ac_monitor", "AC monitor board",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .3), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-5.6, 70.7), (-5.6, 62.6), (-32.4, 62.6)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in ac_monitor.ino: D0 air-in probe, D6 air-out probe, D7 flap contact."])
b.core(xiao=(4.5, 57.0), wio=(23.1, 57.0), rot=0, d0="AIR_IN", d6="AIR_OUT", d7="FLAP")
b.battery(plug=(-29.2, 47.6), fet=(19.6, 64.2), res=(24.4, 64.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
B = "Temperature probes (DS18B20), each on its own pin"
b.jst("J2", "XH", 3, "AIR IN", {1: "+3V3", 2: "AIR_IN", 3: "GND"}, (-15.3, 45.6), 0, {1: "3V", 2: "D", 3: "G"}, B)
b.jst("J3", "XH", 3, "AIR OUT", {1: "+3V3", 2: "AIR_OUT", 3: "GND"}, (-15.3, 54.6), 0, {1: "3V", 2: "D", 3: "G"}, B)
b.res("R2", "4.7k", {1: "+3V3", 2: "AIR_IN"}, (-6.1, 46.4), 90, block=B)
b.res("R3", "4.7k", {1: "+3V3", 2: "AIR_OUT"}, (-6.1, 54.0), 90, block=B)
B = "Flap contact (optional)"
b.jst("J4", "XH", 2, "FLAP", {1: "FLAP_IN", 2: "GND"}, (-28.6, 57.6), 0, None, B)
b.res("R4", "1k", {1: "FLAP", 2: "FLAP_IN"}, (-26.2, 52.6), 0, block=B)
run(b)
