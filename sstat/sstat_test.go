package main

import (
	"math"
	"testing"
)

func TestAdd(t *testing.T) {
	s := Stat{}

	s.Add(-1.0)
	s.Add(1.0)
	s.Add(2.0)
	s.Add(3.0)

	want := Stat{N: 4, Mean: 1.25, M2: 8.75, Min: -1.0, Max: 3.0}
	if s != want {
		t.Errorf("Add(): got: %v, want: %v", s, want)
	}
}

func TestVar(t *testing.T) {
	s := Stat{N: 4, Mean: 1.25, M2: 8.75, Min: -1.0, Max: 3.0}

	want := ((-1.0-s.Mean)*(-1.0-s.Mean) +
		(1.0-s.Mean)*(1.0-s.Mean) +
		(2.0-s.Mean)*(2.0-s.Mean) +
		(3.0-s.Mean)*(3.0-s.Mean)) / 4
	got := s.Var()

	if got != want {
		t.Errorf("Var(): got: %v, want: %v", got, want)
	}
}

func TestStddev(t *testing.T) {
	s := Stat{N: 4, Mean: 1.25, M2: 8.75, Min: -1.0, Max: 3.0}

	want := math.Sqrt(((-1.0-s.Mean)*(-1.0-s.Mean) +
		(1.0-s.Mean)*(1.0-s.Mean) +
		(2.0-s.Mean)*(2.0-s.Mean) +
		(3.0-s.Mean)*(3.0-s.Mean)) / 4)
	got := s.Stddev()

	if got != want {
		t.Errorf("Stddev(): got: %v, want: %v", got, want)
	}
}
