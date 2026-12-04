module full_adder (a, b, cin, cout, sum);
	
	input a, b, cin;
	(* keep *) output cout, sum;
	
	assign cout = (a & b) | (cin & (a ^ b));
	assign sum = a ^ b ^ cin;
	
endmodule


module half_adder (a, b, cout, sum);
	
	input a, b;
	(* keep *) output cout, sum;
	
	assign cout = a & b;
	assign sum = a ^ b;
	
endmodule