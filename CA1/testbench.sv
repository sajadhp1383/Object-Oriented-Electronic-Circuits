module FullAdder_tb;
    logic A, B, Cin;
    logic Sum, Cout;
    FullAdder uut (.*);
    
    initial begin
        
        A = 0; B = 0; Cin = 0;
        #30 A=0; B=0; Cin=1;
        #30 A=0; B=1; Cin=0;
        #30 A=1; B=0; Cin=0;
        #30 A=1; B=0; Cin=1;
        #30 A=1; B=1; Cin=0;
        #30 A=1; B=1; Cin=1;
        #30 $stop;
    end
    
endmodule
