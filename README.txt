Name:- Naga Chaithanya;

What is This Project?
>  A practice of concealing a file, message,image,or video within another file, message, image, or video
1. This project hides secret text inside a BMP image using Least Significant Bit (LSB) technique.
2. During encoding, each bit of the secret message is stored inside the last bit of each pixel of the image.
3. During decoding, the program reads those bits and reconstructs the full hidden message.
4. The image looks the same before and after encoding.

Why This Project is Useful
1. Hide secret credentials
2. Detect data forgery
3. Message Passing 
4. Secure communication 
5. Data protection 
6. No suspicion 
7. cybersecurity learning 
8. digital watermarking 

Where This Project Is Used in Real Life
1. Military and Intelligence Agencies 
2. Digital Watermarking 
3. Secure Messaging Apps
4. Steganography-based Authentication 
5. Forensic Investigations 
6. Anti-piracy Systems 

-------------------------------------------------------------------------------------------

HOW THE PROJECT WORKS

Encoding Operation (Hiding text inside the image)
Command: ./a.out -e input.bmp secret.txt stego.bmp

1 Open required files
- Read original BMP image
- Read secret text file
- Open new output file for encoded image
2 Check image capacity - Make sure image has enough bytes to hide the secret text
3 Copy BMP header (54 bytes) - Keep the original header unchanged
4 Encode Magic String  - Used as a marker to validate during decoding
5 Encode secret file extension - Example: .txt
6 Encode secret file size - Example: 25 bytes
7 Encode secret file data - Hide text, one character = 8 bits = 8 pixels
8 Copy remaining image data - Preserve rest of the original BMP
9 Close all files

---> Decoding Operation (Extracting text from encoded image)
Command: ./a.out -d stego.bmp output.txt

1 Open Stego image file
2 Skip BMP header (54 bytes)
3 Decode Magic String - Confirms the image is valid, If mismatch -> “Not a valid stego image”
4 Decode secret file extension
5 Decode secret file size - Know how many bytes to extract
6 Decode secret file data- Recover the hidden text
7 Write the decoded text to output file


PROJECT SUMMARY

This project teaches:
    File handling in C
    Bitwise operations
    Encoding data in image pixels
    Extracting data from image pixels
    Struct usage
    Modular programming
    Command-line argument handling