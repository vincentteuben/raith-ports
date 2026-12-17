from pathlib import Path
import sys
import struct
import zlib
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from deps import pack
p=b"native kernel bytes"
image=pack(p,4)
assert struct.unpack("<4sHHII",image[:16])==(b"BOOT",4,5,len(p),4)
assert struct.unpack("<I",image[16:20])[0]==zlib.crc32(image[:16]+p)
assert zlib.crc32(image[:15]+b"\x01"+p)!=zlib.crc32(image[:16]+p)
print("BOOT v4 native header+payload CRC: PASS")
