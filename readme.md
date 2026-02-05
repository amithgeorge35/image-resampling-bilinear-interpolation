# Image Resampling using Bilinear Interpolation (C)

This project demonstrates **digital image resampling** for grayscale images using **bilinear interpolation**.  
The implementation resizes an input image by a given scale factor and produces high-quality upscaled or downscaled outputs while preserving smooth intensity transitions.

The focus of this project is on **image processing fundamentals**, not UI or performance optimization.

---

## Project Overview

- Implements **bilinear interpolation** for image resampling
- Works on **grayscale PGM (Portable GrayMap)** images
- Supports both **upscaling** and **downscaling**
- Written in **C**, emphasizing low-level image manipulation
- Includes final output images generated from the implementation

---

## Technique Used: Bilinear Interpolation

Bilinear interpolation computes the intensity value of a new pixel as a weighted average of the four nearest neighboring pixels in the original image.

Compared to nearest-neighbor interpolation, bilinear interpolation:
- Produces smoother results
- Reduces blocky artifacts
- Preserves gradual intensity changes

This technique is widely used in image processing pipelines and computer vision systems.

---

## T values used for upscaling and downscaling are :

- Upscaling - 2
- Downsclaing - 0.75

The code needs to be executed twice to obtain the desired output. 
Initially, it should be invoked with the input image, output image, 
and upscaling factor provided in the command line terminal to produce the upscaled image. 
Subsequently, it should be run again with the input image, output image, 
and downscaling factor specified in the command line terminal to generate the downscaled image.

## File Format

- Input and output images use the **PGM (P5)** format
- PGM is a simple grayscale image format commonly used in academic image processing work
- Pixel values range from 0 to 255

---

## Technologies Used

- C programming language
- Basic file I/O
- Digital image processing concepts
- Bilinear interpolation algorithm

## Key Learning Outcomes

- Understanding pixel coordinate mapping during resampling
- Implementing bilinear interpolation mathematically
- Working with raw image file formats (PGM)
- Applying image processing concepts using low-level C code

