#include <iostream>
#include <random>
#include <chrono>

using namespace std;

// Function to generate a 6-digit OTP
int generateOTP()
{
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> distribution(100000, 999999);

    return distribution(gen);
}

int main()
{
    int otp, enteredOTP;
    int choice;
    int attempts = 0;

    bool otpGenerated = false;
    bool verified = false;

    chrono::steady_clock::time_point startTime;

    do
    {
        cout << "\n===== OTP Authentication System =====" << endl;

        cout << "1. Generate OTP" << endl;
        cout << "2. Verify OTP" << endl;
        cout << "3. Resend OTP" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:

                otp = generateOTP();

                startTime = chrono::steady_clock::now();

                attempts = 0;
                otpGenerated = true;
                verified = false;

                cout << "Your OTP is: " << otp << endl;
                cout << "OTP is valid for 30 seconds." << endl;

                break;

            case 2:

                if (!otpGenerated)
                {
                    cout << "Please generate OTP first." << endl;
                    break;
                }

                while (attempts < 3)
                {
                    cout << "Enter your OTP: ";
                    cin >> enteredOTP;

                    auto currentTime = chrono::steady_clock::now();

                    auto elapsed = chrono::duration_cast<chrono::seconds>(
                        currentTime - startTime).count();

                    if (elapsed >= 30)
                    {
                        cout << "OTP has expired!" << endl;
                        cout << "Please resend OTP." << endl;

                        otpGenerated = false;
                        break;
                    }

                    if (enteredOTP == otp)
                    {
                        cout << "OTP verified successfully!" << endl;
                        cout << "Access Granted." << endl;

                        verified = true;
                        otpGenerated = false;

                        break;
                    }
                    else
                    {
                        attempts++;

                        cout << "Incorrect OTP!" << endl;
                        cout << "Remaining attempts: "
                             << 3 - attempts << endl;
                    }
                }

                if (attempts == 3 && !verified)
                {
                    cout << "Maximum attempts exceeded." << endl;
                    cout << "Access Denied." << endl;

                    otpGenerated = false;
                }

                break;

            case 3:

                otp = generateOTP();

                startTime = chrono::steady_clock::now();

                attempts = 0;
                otpGenerated = true;
                verified = false;

                cout << "New OTP: " << otp << endl;
                cout << "OTP is valid for 30 seconds." << endl;

                break;

            case 4:

                cout << "Thank you for using the system." << endl;
                break;

            default:

                cout << "Invalid choice!" << endl;
        }

    } while (choice != 4);

    return 0;
}
