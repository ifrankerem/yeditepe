`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/05/2026 02:18:58 AM
// Design Name: 
// Module Name: Decoder1to2_tb
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module Decoder1to2_tb;

reg     test_E;
reg     test_A0;
wire    test_D0;
wire    test_D1;



Decoder1to2 uut(

    .E(test_E),
    .A0(test_A0),
    .D0(test_D0),
    .D1(test_D1)
);
   
  initial begin
        test_E = 1'b0;
        test_A0 = 1'b0;
        #10;

        $display("E=%b A0=%b -> D0=%b D1=%b",
                 test_E, test_A0, test_D0, test_D1);

        if (test_D0 !== 1'b0 || test_D1 !== 1'b0)
            $fatal(1, "Beklenen: D0=0 D1=0");


        test_E = 1'b0;
        test_A0 = 1'b1;
        #10;

        $display("E=%b A0=%b -> D0=%b D1=%b",
                 test_E, test_A0, test_D0, test_D1);

        if (test_D0 !== 1'b0 || test_D1 !== 1'b0)
            $fatal(1, "Beklenen: D0=0 D1=0");


        test_E = 1'b1;
        test_A0 = 1'b0;
        #10;

        $display("E=%b A0=%b -> D0=%b D1=%b",
                 test_E, test_A0, test_D0, test_D1);

        if (test_D0 !== 1'b1 || test_D1 !== 1'b0)
            $fatal(1, "Beklenen: D0=1 D1=0");


        test_E = 1'b1;
        test_A0 = 1'b1;
        #10;

        $display("E=%b A0=%b -> D0=%b D1=%b",
                 test_E, test_A0, test_D0, test_D1);

        if (test_D0 !== 1'b0 || test_D1 !== 1'b1)
            $fatal(1, "Beklenen: D0=0 D1=1");


        $display("4 testin tamami gecti.");
        $finish;
    end


endmodule
