import random

width = 10
height = 10
pool = ('  ','  ', '# ')
for y in range(height):
    line = ""
    for x in range(height):
        if x == 1 and y == 1: line += 'S'
        elif x == width-2 and y == height-2: line += 'E'
        else: line += random.choice(pool)
    print(line)