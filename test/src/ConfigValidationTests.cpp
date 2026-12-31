#include "gtest/gtest.h"
#include "Operations/Operation_ReluctorUniversal1x.h"
#include "Operations/Operation_ReluctorUniversalMissingTeeth.h"

using namespace OperationArchitecture;
using namespace ReluctorOperations;

TEST(ConfigValidationTests, BothEdgesRequiresTheFallingPosition)
{
    struct
    {
        Operation_ReluctorUniversal1xConfig config;
        float falling;
    } image{{BothEdges, 10}, 20};
    EXPECT_FALSE(image.config.Validate(sizeof(image.config)));
    EXPECT_TRUE(image.config.Validate(sizeof(image)));
    image.config.Mode = RisingEdge;
    EXPECT_TRUE(image.config.Validate(sizeof(image.config)));
    EXPECT_FALSE(image.config.Validate(sizeof(image)));
}

TEST(ConfigValidationTests, MissingTeethRequiresTwoRemainingTeeth)
{
    Operation_ReluctorUniversalMissingTeethConfig config{0, 3, 3, 2, 0};
    EXPECT_FALSE(config.Validate(sizeof(config)));
    config.NumberOfTeeth = 4;
    EXPECT_TRUE(config.Validate(sizeof(config)));
}
