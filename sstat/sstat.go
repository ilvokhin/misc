package main

import (
	"bufio"
	"bytes"
	"fmt"
	"log"
	"math"
	"os"
	"strconv"
)

type Stat struct {
	N    uint64
	Mean float64
	M2   float64
	Min  float64
	Max  float64
}

func (s *Stat) Add(value float64) {
	// Implementation of Welford's online algorithm.
	s.N++
	prevMean := s.Mean
	s.Mean += (value - prevMean) / float64(s.N)
	s.M2 += (value - prevMean) * (value - s.Mean)
	if s.N != 1 {
		s.Min = min(s.Min, value)
		s.Max = max(s.Max, value)
	} else {
		s.Min = value
		s.Max = value
	}
}

func (s *Stat) Var() float64 {
	if s.N == 0 {
		return 0
	}
	return s.M2 / float64(s.N)
}

func (s *Stat) Stddev() float64 {
	if s.N == 0 {
		return 0
	}
	return math.Sqrt(s.Var())
}

func main() {
	s := Stat{}

	scanner := bufio.NewScanner(os.Stdin)
	for scanner.Scan() {
		for f := range bytes.FieldsSeq(scanner.Bytes()) {
			val, err := strconv.ParseFloat(string(f), 64)
			if err != nil {
				log.Fatal(err)
			}
			s.Add(val)
		}
	}

	stdout := bufio.NewWriter(os.Stdout)
	defer stdout.Flush()

	fmt.Fprintf(
		stdout,
		"N: %v\n"+
			"Min: %v\n"+
			"Max: %f\n"+
			"Mean: %f\n"+
			"Var: %f\n"+
			"Stddev: %f\n",
		s.N,
		s.Min,
		s.Max,
		s.Mean,
		s.Var(),
		s.Stddev(),
	)
}
