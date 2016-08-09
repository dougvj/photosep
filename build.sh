for i in *.c
do
    gcc $i -o ${i%.c} -O3
done
