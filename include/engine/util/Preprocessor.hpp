#pragma once

#define BBOC_EXPAND(X) X

#define BBOC_CONCAT_BASE(X, Y) X ## Y
#define BBOC_CONCAT(X, Y) BBOC_CONCAT_BASE(X, Y)
