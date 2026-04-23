#include <iostream>
#include <cmath>
#include <fstream>
#include "MidiFile.h"

using namespace std;
using namespace smf;

int main() {
    MidiFile mid;

    if (!mid.read("input.mid")) {
        cout << "Khong doc duoc file MIDI!" << endl;
        return 1;
    }

    mid.doTimeAnalysis();
    mid.linkNotePairs();

    ofstream out("output.txt"); // file output

    int motor = 0;

    for (int track = 0; track < mid.getTrackCount(); track++) {
        for (int i = 0; i < mid[track].size(); i++) {

            MidiEvent& ev = mid[track][i];

            if (ev.isNoteOn()) {
                int pitch = ev.getKeyNumber();
                double start = ev.seconds;
                double duration = ev.getDurationInSeconds();

                // convert sang Hz
                double freq = 440.0 * pow(2.0, (pitch - 69) / 12.0);

                // ghi ra file theo format chuẩn
                out << "M" << motor << ","
                    << (int)freq << ","
                    << start << ","
                    << duration << endl;

                motor = (motor + 1) % 3;
            }
        }
    }

    out.close();

    cout << "Da xuat file output.txt!" << endl;

    return 0;
}