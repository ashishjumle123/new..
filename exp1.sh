echo "ENTER ADDRESS BOOK NAME:"
read fname
touch $fname
echo -e "ADDRESS BOOK CREATED\n"
echo -e "NAME\t\t ID \t DOB\t\tADDRESS\t MOB_NO\t\t SALARY">>$fname

while true
do
echo -e "ADDRESS BOOK :\n"
echo -e "1.CREATE ADDRESS BOOK\n"
echo -e "2.VIEW ADDRESS BOOK\n"
echo -e "3.INSERT A RECORD\n"
echo -e "4.DELETE A RECORD\n"
echo -e "5.MODIFY A RECORD\n"
echo -e "6.SEARCH A RECORD\n"
echo -e "7.EXIT FROM ADDRESS BOOK\n"
echo -e "ENTER YOUR CHOICE"
read ch

case $ch in
	1) echo -e "Enter number of record to enter:"
	   read n
	   for ((i=0;i<$n;i++))
	   do
	   	echo -e "ENTER NAME:\t"
	   	read ename
	  	echo -e "ENTER ID OF EMPLOYEE\t"
	  	read eid
	  	echo -e "ENTER DOB OF EMPLOYEE\t"
	  	read edob
	  	echo -e "ENTER ADDRESS OF EMPLOYEE\t"
	  	read eadd
	  	echo -e "ENTER MOBILE NO. OF EMPLOYEE\t"
	  	read emob
	  	echo -e "ENTER SALARY OF EMPLOYEE\t"
	  	read esal
	  	
	  	echo -e "$ename\t\t $eid \t $edob\t/t $eadd\t $emob\t\t $esal">>$fname
	   done
	   ;;
	   
	2) cat $fname
	   ;;
	   
	3) echo -e "ENTER NAME:\t"
	   	read ename
	  	echo -e "ENTER ID OF EMPLOYEE\t"
	  	read eid
	  	echo -e "ENTER DOB OF EMPLOYEE\t"
	  	read edob
	  	echo -e "ENTER ADDRESS OF EMPLOYEE\t"
	  	read eadd
	  	echo -e "ENTER MOBILE NO. OF EMPLOYEE\t"
	  	read emob
	  	echo -e "ENTER SALARY OF EMPLOYEE\t"
	  	read esal
	  	
	  	echo -e "$ename\t\t $eid \t $edob\t/t $eadd\t $emob\t\t $esal">>$fname
	;;
	
	4) echo -e "Enter employee ID to delete: \n"
	   read eid
	   
	   if grep -w $eid $fname
	   then
	   	grep -wv $eid $fname >> temp
	   	rm $fname
	   	mv temp $fname
	   	echo -e "Record Deleted\n"
	   else
	   	echo -e "Employee not found\n"
	   fi
	;;
	
	5) echo -e "Enter ID to modify: "
	   read eid
	   
	   if grep -w $eid $fname
	   then
	   	grep -wv $eid $fname >> temp
	   	rn $fname
	   	mv temp $fname
	   	echo -e "enter modified record"
			echo -e "ENTER NAME OF EMPLOYEE\t"
	  		read ename
	  		echo -e "ENTER ID OF EMPLOYEE\t"
	  		read eid
	  		echo -e "ENTER DOB OF EMPLOYEE\t"
	  		read edob
	  		echo -e "ENTER ADDRESS OF EMPLOYEE\t"
	  		read eadd
	  		echo -e "ENTER MOBILE NO. OF EMPLOYEE\t"
	  		read emob
	  		echo -e "ENTER SALARY OF EMPLOYEE\t"
	  		read esal
	  		echo -e " $ename \t $eid \t $edob\t\t $eadd \t $emob \t $esal \n">>$fname
	   else
	   	echo -e "Record not found\n"
	   fi
	;;
	
	6) echo -e "Enter id to search: "
	   read eid
	   
	   result=$(grep -w $eid $fname)
	   
	   if [ -n "$result" ]
	   then
	   	grep -w $eid $fname
	   	echo -e "Record found"
	   else
	   	echo -e "Record not found"
	   fi
	;;
	
	7) echo -e "Exiting program..."
	   exit 0
	;;
esac
done
