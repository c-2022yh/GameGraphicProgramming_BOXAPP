#include <windows.h> // for XMVerifyCPUSupport
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <iostream>
#include "MathHelper.h"
using namespace std;
using namespace DirectX;
using namespace DirectX::PackedVector;

// Overload the  "<<" operators so that we can use cout to 
// output XMVECTOR and XMMATRIX objects.
ostream& XM_CALLCONV operator << (ostream& os, FXMVECTOR v)
{
    XMFLOAT4 dest;
    XMStoreFloat4(&dest, v);

    os << "(" << dest.x << ", " << dest.y << ", " << dest.z << ", " << dest.w << ")";
    return os;
}

ostream& XM_CALLCONV operator << (ostream& os, FXMMATRIX m)
{
    for (int i = 0; i < 4; ++i)
    {
        os << XMVectorGetX(m.r[i]) << "\t";
        os << XMVectorGetY(m.r[i]) << "\t";
        os << XMVectorGetZ(m.r[i]) << "\t";
        os << XMVectorGetW(m.r[i]);
        os << endl;
    }
    return os;
}


int main()
{
    // Check support for SSE2 (Pentium4, AMD K8, and above).
    if (!XMVerifyCPUSupport())
    {
        cout << "directx math not supported" << endl;
        return 0;
    }

    XMMATRIX A(1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 2.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 4.0f, 0.0f,
        1.0f, 2.0f, 3.0f, 1.0f);

    XMMATRIX B = XMMatrixIdentity();

    XMMATRIX C = A * B;

    XMMATRIX D = XMMatrixTranspose(A);

    XMVECTOR det = XMMatrixDeterminant(A);
    XMMATRIX E = XMMatrixInverse(&det, A);

    XMMATRIX F = A * E;

    cout << "A = " << endl << A << endl;
    cout << "B = " << endl << B << endl;
    cout << "C = A*B = " << endl << C << endl;
    cout << "D = transpose(A) = " << endl << D << endl;
    cout << "det = determinant(A) = " << det << endl << endl;
    cout << "E = inverse(A) = " << endl << E << endl;
    cout << "F = A*E = " << endl << F << endl;


    XMMATRIX Rx90 = XMMatrixRotationX(XM_PIDIV2); // Try `90` to check the unit
    cout << "Rx90 = " << endl << Rx90 << endl;
    XMMATRIX Tx3 = XMMatrixTranslation(3., 0., 0.);
    cout << "Tx3 = " << endl << Tx3 << endl;

    //XMMATRIX P_pers = XMMatrixPerspectiveFovLH(0.25f * MathHelper::Pi, 1.0f, 1.0f, 1000.0f);
    XMMATRIX P_pers = XMMatrixPerspectiveFovLH(0.5f * MathHelper::Pi, 1.0f, 0.0001f, 1.0f);
    cout << "P_pers = " << endl << P_pers << endl;

    //XMMATRIX P_orth = XMMatrixOrthographicLH(1.0f, 1.0f, 1.0f, 1000.0f);
    XMMATRIX P_orth = XMMatrixOrthographicLH(2.0f, 2.0f, 0.0001f, 1.0f);
    cout << "P_orth = " << endl << P_orth << endl;
 
    return 0;
}