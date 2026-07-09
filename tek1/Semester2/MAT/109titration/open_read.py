##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-109titration-leo.quinzler
## File description:
## open_read
##

import sys, csv, os

def read_file(filename):

    volumes = []
    ph = []

    with open(filename, newline='\n') as csvfile:

        reader = csv.reader(csvfile, delimiter=';')

        for row in reader:

            try:
                volumes.append(float(row[0]))
                ph.append(float(row[1]))

            except ValueError:
                print("ERROR: Invalid data format in CSV file", file=sys.stderr)
                exit(84)

    return volumes, ph


def try_open(filename):

    if (os.path.exists(filename) == 0):
        print(f"ERROR: file {filename} does not exist", file=sys.stderr)
        sys.exit(84)

    name, extension = os.path.splitext(filename)
    if (extension != '.csv'):
        print(f"ERROR: file {filename} does not have the correct extension", file=sys.stderr)
        sys.exit(84)

    if (os.path.getsize(filename) == 0):
        print(f"ERROR: file {filename} is empty", file=sys.stderr)
        sys.exit(84)
    try:
        volume, ph = read_file(filename)

    except FileNotFoundError:
        print(f"ERROR: file {filename} not found", file=sys.stderr)
        sys.exit(84)

    return volume, ph
