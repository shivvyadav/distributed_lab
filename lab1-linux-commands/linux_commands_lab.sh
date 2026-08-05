
echo "=== who am i / id ==="
who am i
id

echo "=== filesystem ==="
pwd
ls
ls -l
mkdir subdir1
cd subdir1
pwd
cd ..
rmdir subdir1
echo "hello" > file1
cp file1 file2
rm file2

echo "=== text files ==="
printf 'line1\nline2\nline3\n' > sample.txt
head -n 2 sample.txt
tail -n 1 sample.txt
cat sample.txt

echo "=== processes ==="
ps
ps -l 2>/dev/null || ps
sleep 60 &
kill $!
wait 2>/dev/null

echo "=== done ==="
rm -f file1 sample.txt
