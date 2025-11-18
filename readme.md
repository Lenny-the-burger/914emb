# SCP-914 output analyzer
This repo contains code to analyze the outputs of SCP-914 via an embedding space. 

Things are described by several words seperated by a space. This only accounts for the input, 1:1, coarse, and fine settings. These are just stored as vectors in the source because I only have 11 samples so whatever. 

The embedding is sourced from Glove's 11.9B 50d embeddings.

This repo contains a c++ program that reads the embedding and does the heavy math, and a python script to do k means because im not writing it myself.