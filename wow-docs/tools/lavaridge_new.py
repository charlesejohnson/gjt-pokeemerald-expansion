# Firelands (Lavaridge gym) single-floor layout generator. Writes data/layouts/LavaridgeTown_Gym_1F/map.bin
import struct,sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
W,H=18,23
FLOOR=(0,3); WALL=(1,0)
b=[[(518,)+WALL for _ in range(W)] for _ in range(H)]
def put(x,y,m,c=0,e=0): b[y][x]=(m,c,e)
def floor(x,y,first_col=False,top=False):
    if top: put(x,y,513 if first_col else 514,0,3)
    else: put(x,y,521 if first_col else 520,0,3)
def wallpair(x0,x1,y):
    for x in range(x0,x1+1):
        put(x,y,518,1,0); put(x,y+1,526,1,0)
# row 0-1: north wall of top rooms
wallpair(0,W-1,0)
for x in (5,11,17): put(x,0,516,1,0)
# top rooms (rows 2-6): UL x0-4, RAG x6-10, UR x12-16
for (xa,xb) in ((0,4),(6,10),(12,16)):
    for y in range(2,7):
        for x in range(xa,xb+1): floor(x,y,x==xa,y==2)
for x in (5,11,17):
    for y in range(1,9): put(x,y,524,1,0)
# leader platform in RAG room: rows 3-4, x6-10
for i,m in enumerate((536,537,538,539,540)): put(6+i,3,m,*( (1,0) if m in (536,540) else (0,0)))
for i,m in enumerate((544,545,546,547,548)): put(6+i,4,m,*((0,0) if 544<m<548 else (1,0)))
# hall north wall rows 7-8 with openings at x=2,8,14
wallpair(0,W-1,7)
for x in (2,8,14):
    for y in (7,8): put(x,y,520,0,3)
for x in (5,11,17):
    put(x,7,524,1,0); put(x,8,524,1,0)
# hall rows 9-12
for y in range(9,13):
    for x in range(0,17): floor(x,y,x==0,y==9)
    put(17,y,524,1,0)
# lower: flanks solid, corridor x6-10 rows 13-21
for y in range(13,H):
    for x in range(W):
        if 6<=x<=10: floor(x,y,False,False)
        else: put(x,y,524,1,0)
for y in range(13,H): put(6,y,521,0,3)
# door mat
put(8,H-1,6,0,3); put(9,H-1,7,0,3)
def blocks(): return [(m&0x3ff)|(c<<10)|(e<<12) for row in b for (m,c,e) in row]
if __name__=='__main__':
    bl=blocks()
    open('data/layouts/LavaridgeTown_Gym_1F/map.bin','wb').write(struct.pack('<%dH'%len(bl),*bl))
    os.environ.setdefault('GJT_SECONDARY','lavaridge_gym')
