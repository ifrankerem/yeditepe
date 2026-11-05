`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/05/2026 12:09:20 AM
// Design Name: 
// Module Name: twos_complement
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


module twos_complement(

input   wire[7:0] in,    // 8 bit giris
output  wire[7:0] out   //8 bit cikis

    );
    
    
    assign out = ~in + 8'b00000001; //tersini al 1 ekle = 2's complement
    //devrede clock yok bunlara combinational devre diyoruz
endmodule
