set -x
for i in *.c
do
    gcc $i -o ${i%.c} -g
done
