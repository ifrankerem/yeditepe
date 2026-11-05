`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/05/2026 03:02:01 AM
// Design Name: 
// Module Name: Decoder2to4_tb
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


module Decoder2to4_tb;


reg     test_E;
reg     test_A0;
reg     test_A1;
wire    test_D0;
wire    test_D1;
wire    test_D2;
wire    test_D3;



Decoder2to4 uut(

    .E(test_E),
    .A0(test_A0),
    .A1(test_A1),
    .D0(test_D0),
    .D1(test_D1),
    .D2(test_D2),
    .D3(test_D3)
);


 initial begin
        test_E = 0;
        test_A0 = 0;
        test_A1 = 0;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b0000)
            $fatal(1, "Beklenen: 0000");

        test_E = 0;
        test_A0 = 0;
        test_A1 = 1;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b0000)
            $fatal(1, "Beklenen: 0000");

        test_E = 0;
        test_A0 = 1;
        test_A1 = 0;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b0000)
            $fatal(1, "Beklenen: 0000");

        test_E = 0;
        test_A0 = 1;
        test_A1 = 1;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b0000)
            $fatal(1, "Beklenen: 0000");

        test_E = 1;
        test_A0 = 0;
        test_A1 = 0;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b0001)
            $fatal(1, "Beklenen: 0001");

        test_E = 1;
        test_A0 = 0;
        test_A1 = 1;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b0010)
            $fatal(1, "Beklenen: 0010");

        test_E = 1;
        test_A0 = 1;
        test_A1 = 0;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b0100)
            $fatal(1, "Beklenen: 0100");

        test_E = 1;
        test_A0 = 1;
        test_A1 = 1;
        #10;
        $display("E=%b A0=%b A1=%b -> D3D2D1D0=%b",
                 test_E, test_A0, test_A1,
                 {test_D3, test_D2, test_D1, test_D0});
        if ({test_D3, test_D2, test_D1, test_D0} !== 4'b1000)
            $fatal(1, "Beklenen: 1000");

        $display("8 testin tamami gecti.");
        $finish;
    end


endmodule
