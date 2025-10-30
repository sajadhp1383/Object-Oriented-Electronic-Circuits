
module FullAdder (
    input logic A, B, Cin,
    output logic Sum, Cout
);
    logic S1, T1, T2, T3;
    xor #5 xor1(S1, A, B);
    xor #5 xor2(Sum, S1, Cin);
    and #5 and1(T1, A, B);
    and #5 and2(T2, A, Cin);
    and #5 and3(T3, B, Cin);
    or #5 or1(Cout, T1, T2, T3);
    
endmodule