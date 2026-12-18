CS1002 Programming Fundamentals - Assignment 3

Files:
Q1_Conway.c + input.txt
Q2_3D_FFT.c + grid3d.txt
Q3_Polymorphic_Geometry.c
Q4_Pentagon_Pattern.c + Q4_N7.png + Q4_N21.png
Q5_Another_Pattern.c + Q5_N7.png + Q5_N21.png
Q6_Taxicab_Numbers.c
Q7_Convex_Hull.c + points.txt

Compile:
gcc Q1_Conway.c -o q1
./q1 input.txt

gcc Q2_3D_FFT.c -o q2 -lm
./q2
(Q2 reads grid3d.txt from the current folder.)

gcc Q3_Polymorphic_Geometry.c -o q3 -lm
./q3

gcc Q4_Pentagon_Pattern.c -o q4 -lm
./q4
Run with 7 and 21 to generate/check the pattern screenshots.

gcc Q5_Another_Pattern.c -o q5 -lm
./q5
Run with 7 and 21 to generate/check the pattern screenshots.

gcc Q6_Taxicab_Numbers.c -o q6
./q6 3

gcc Q7_Convex_Hull.c -o q7 -lm
./q7
(Q7 reads points.txt from the current folder.)

Notes:
- Q2 uses radix-2 FFT, so N must be a power of two. It performs XY 2D FFTs,
  the required transpose, and the remaining Z-axis 1D FFT for a true 3D FFT.
- Q4/Q5 patterns are reconstructed from the assignment's visual examples;
  the PDF does not provide a precise coordinate-generation rule for them.
- Q6 is a dynamically expanding pair-sum search. Very large requested N can
  require substantial time and memory.
